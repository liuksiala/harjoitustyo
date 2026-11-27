/*
 * wish.c - CT30A3370 harjoitustyo, Project 3: Unix Shell
 * Tekija: Vili Liuksiala
 *
 * Yksinkertainen komentotulkki (Wisconsin Shell, wish).
 *   ./wish             interaktiivinen tila, kehote "wish> "
 *   ./wish batch.txt   eratila, komennot luetaan tiedostosta ilman kehotetta
 *
 * Ominaisuudet:
 *   - ulkoiset komennot parametreineen: fork + execv, ohjelma haetaan hakupolusta (access X_OK)
 *   - sisaanrakennetut komennot: exit, cd <hakemisto>, path [hakemisto ...]
 *   - uudelleenohjaus: komento [parametrit] > tiedosto  (stdout ja stderr samaan tiedostoon)
 *   - rinnakkaiset komennot: cmd1 & cmd2 args & cmd3   (kaikki kaynnistetaan ennen odotusta)
 *   - vaihteleva maara valilyonteja ja sarkaimia; operaattorit > ja & eivat vaadi valilyonteja
 *   - eri virhetyypeille omat virheilmoitukset stderriin (LUT:n lisays tehtavaan 22.11.2018)
 *
 * Kaannos:
 *   gcc -Wall -Werror -o wish wish.c                     (tarkat virheilmoitukset)
 *   gcc -Wall -Werror -DSTANDARD_ERRORS -o wish wish.c   (alkuperainen "An error has occurred"
 *                                                         jokaisesta virheesta, OSTEP-testeja varten)
 *
 * Lahteet: OSTEP-projektin tehtavananto (github.com/remzi-arpacidusseau/ostep-projects,
 * processes-shell), OSTEP luku 5 (Process API), man-sivut getline(3), strsep(3),
 * fork(2), execv(3), waitpid(2), dup2(2), access(2), chdir(2).
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_PATHS 64
#define MAX_ARGS 128
#define MAX_CMDS 64

/* Hakupolku: aluksi vain /bin. path-komento korvaa koko listan. */
static char *paths[MAX_PATHS];
static int npaths = 0;

/* Yksi jasennetty komento */
typedef struct {
    char *argv[MAX_ARGS];   /* NULL-paatteinen parametritaulukko execv:lle */
    int argc;
    char *outfile;          /* uudelleenohjauksen kohde tai NULL */
} command_t;

/*
 * Tulostaa virheilmoituksen stderriin write-kutsulla.
 * Oletuksena ilmoitus kertoo, mika meni vikaan. Kun ohjelma kaannetaan lipulla
 * -DSTANDARD_ERRORS, tulostetaan tehtavanannon vakioilmoitus jokaisesta virheesta.
 */
static void error_msg(const char *fmt, ...) {
#ifdef STANDARD_ERRORS
    (void)fmt;
    char error_message[30] = "An error has occurred\n";
    write(STDERR_FILENO, error_message, strlen(error_message));
#else
    char buf[512];
    int len = snprintf(buf, sizeof(buf), "wish: ");
    va_list ap;
    va_start(ap, fmt);
    len += vsnprintf(buf + len, sizeof(buf) - len, fmt, ap);
    va_end(ap);
    if (len > (int)sizeof(buf) - 2)
        len = sizeof(buf) - 2;
    buf[len++] = '\n';
    write(STDERR_FILENO, buf, len);
#endif
}

/* Korvaa hakupolun annetuilla hakemistoilla (path-komento) */
static void set_path(char **dirs, int n) {
    for (int i = 0; i < npaths; i++)
        free(paths[i]);
    npaths = 0;
    for (int i = 0; i < n && npaths < MAX_PATHS; i++) {
        paths[npaths] = strdup(dirs[i]);
        if (paths[npaths] == NULL) {
            error_msg("out of memory");
            exit(1);
        }
        npaths++;
    }
}

/* Palauttaa merkkijonon ilman alun ja lopun valilyonteja (muokkaa paikallaan) */
static char *trim(char *s) {
    while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r')
        s++;
    char *end = s + strlen(s);
    while (end > s && (end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\n' || end[-1] == '\r'))
        *--end = '\0';
    return s;
}

/* Pilkkoo merkkijonon sanoiksi valilyontien ja sarkainten kohdalta */
static int split_words(char *s, char **words, int max) {
    int n = 0;
    char *tok;
    while ((tok = strsep(&s, " \t\r\n")) != NULL) {
        if (*tok == '\0')
            continue;              /* perakkaiset valilyonnit tuottavat tyhjia sanoja */
        if (n >= max - 1)
            return -1;
        words[n++] = tok;
    }
    words[n] = NULL;
    return n;
}

/*
 * Jasentaa yhden komennon (rinnakkaisten komentojen yksi osa).
 * Palauttaa 0 = ok, 1 = tyhja komento (ohitetaan), -1 = virhe (ilmoitettu jo).
 */
static int parse_command(char *text, command_t *cmd) {
    cmd->argc = 0;
    cmd->outfile = NULL;
    cmd->argv[0] = NULL;

    char *redir = strchr(text, '>');
    if (redir != NULL) {
        if (strchr(redir + 1, '>') != NULL) {
            error_msg("redirection: only one '>' operator allowed");
            return -1;
        }
        *redir = '\0';
        char *targets[MAX_ARGS];
        int nt = split_words(redir + 1, targets, MAX_ARGS);
        if (nt != 1) {
            error_msg(nt == 0 ? "redirection: missing output file"
                              : "redirection: exactly one output file allowed");
            return -1;
        }
        cmd->outfile = targets[0];
    }

    cmd->argc = split_words(text, cmd->argv, MAX_ARGS);
    if (cmd->argc < 0) {
        error_msg("too many arguments");
        return -1;
    }
    if (cmd->argc == 0) {
        if (cmd->outfile != NULL) {
            error_msg("redirection: no command before '>'");
            return -1;
        }
        return 1;
    }
    return 0;
}

/*
 * Suorittaa sisaanrakennetun komennon, jos komento on sellainen.
 * Palauttaa 1, jos komento kasiteltiin, muuten 0.
 */
static int run_builtin(command_t *cmd) {
    char *name = cmd->argv[0];
    if (strcmp(name, "exit") == 0) {
        if (cmd->argc != 1) {
            error_msg("exit: takes no arguments");
            return 1;
        }
        exit(0);
    }
    if (strcmp(name, "cd") == 0) {
        if (cmd->argc != 2) {
            error_msg("cd: expected exactly one argument, got %d", cmd->argc - 1);
            return 1;
        }
        if (chdir(cmd->argv[1]) == -1)
            error_msg("cd: %s: %s", cmd->argv[1], strerror(errno));
        return 1;
    }
    if (strcmp(name, "path") == 0) {
        set_path(cmd->argv + 1, cmd->argc - 1);
        return 1;
    }
    return 0;
}

/* Etsii suoritettavan ohjelman hakupolusta. Palauttaa varatun polun tai NULL. */
static char *find_executable(const char *name) {
    for (int i = 0; i < npaths; i++) {
        char *full;
        if (asprintf(&full, "%s/%s", paths[i], name) == -1)
            return NULL;
        if (access(full, X_OK) == 0)
            return full;
        free(full);
    }
    return NULL;
}

/* Kaynnistaa ulkoisen komennon lapsiprosessissa. Palauttaa lapsen PID:n tai -1. */
static pid_t launch(command_t *cmd) {
    char *prog = find_executable(cmd->argv[0]);
    if (prog == NULL) {
        error_msg(npaths == 0 ? "%s: command not found (path is empty)"
                              : "%s: command not found", cmd->argv[0]);
        return -1;
    }

    pid_t pid = fork();
    if (pid == -1) {
        error_msg("fork failed: %s", strerror(errno));
        free(prog);
        return -1;
    }
    if (pid == 0) {
        /* lapsi: uudelleenohjaus ennen execv-kutsua, jolloin se periytyy ohjelmalle */
        if (cmd->outfile != NULL) {
            int fd = open(cmd->outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd == -1) {
                error_msg("cannot open output file '%s': %s", cmd->outfile, strerror(errno));
                _exit(1);
            }
            dup2(fd, STDOUT_FILENO);    /* stdout tiedostoon */
            dup2(fd, STDERR_FILENO);    /* tehtavanannon mukaan myos stderr */
            close(fd);
        }
        execv(prog, cmd->argv);
        error_msg("%s: %s", cmd->argv[0], strerror(errno));   /* tanne vain jos execv epaonnistui */
        _exit(1);
    }
    free(prog);
    return pid;
}

/* Kasittelee yhden syoterivin: pilkkoo &-merkeista, kaynnistaa kaikki ja odottaa niita */
static void process_line(char *line) {
    char *parts[MAX_CMDS];
    int nparts = 0;
    char *rest = line;
    char *part;
    while ((part = strsep(&rest, "&")) != NULL) {
        if (nparts >= MAX_CMDS) {
            error_msg("too many parallel commands");
            return;
        }
        parts[nparts++] = part;
    }

    pid_t pids[MAX_CMDS];
    int nchildren = 0;

    for (int i = 0; i < nparts; i++) {
        command_t cmd;
        int r = parse_command(trim(parts[i]), &cmd);
        if (r != 0)
            continue;                    /* tyhja tai virheellinen osa ohitetaan */
        if (run_builtin(&cmd))
            continue;
        pid_t pid = launch(&cmd);
        if (pid > 0)
            pids[nchildren++] = pid;
    }

    /* rinnakkaiset komennot on kaynnistetty; odotetaan vasta nyt kaikkia */
    for (int i = 0; i < nchildren; i++)
        waitpid(pids[i], NULL, 0);
}

int main(int argc, char *argv[]) {
    FILE *input = stdin;
    int interactive = 1;

    if (argc > 2) {
        error_msg("usage: %s [batchfile]", argv[0]);
        exit(1);
    }
    if (argc == 2) {
        input = fopen(argv[1], "r");
        if (input == NULL) {
            error_msg("cannot open batch file '%s': %s", argv[1], strerror(errno));
            exit(1);
        }
        interactive = 0;
    }

    char *initial[] = { "/bin" };
    set_path(initial, 1);

    char *line = NULL;
    size_t cap = 0;
    while (1) {
        if (interactive) {
            printf("wish> ");
            fflush(stdout);
        }
        if (getline(&line, &cap, input) == -1)
            break;                       /* EOF: lopetetaan siististi */
        process_line(line);
    }
    free(line);
    set_path(NULL, 0);
    if (input != stdin)
        fclose(input);
    exit(0);
}
