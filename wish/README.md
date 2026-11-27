# Project 3: Unix Shell (wish)

Yksinkertainen komentotulkki.

```
./wish            # interaktiivinen tila, kehote "wish> "
./wish batch.txt  # eratila, komennot tiedostosta, ei kehotetta
```

Kääntäminen: `make` tuottaa kaksi ohjelmaa:

- `wish` tulostaa tarkat virheilmoitukset (esim. `wish: cd: expected exactly one argument, got 2`).
- `wish-std` on käännetty lipulla `-DSTANDARD_ERRORS`, ja se tulostaa jokaisesta virheestä tehtävänannon vakioilmoituksen `An error has occurred`. Tätä käytetään OSTEP-testeissä, jotka vertaavat stderriä täsmälleen.

## Rakenne

| Funktio | Tehtävä |
| --- | --- |
| `main` | Parametrien tarkistus, batch-tiedoston avaus, lukusilmukka (`getline`), EOF:ssa `exit(0)` |
| `process_line` | Pilkkoo rivin `&`-merkeistä rinnakkaisiksi komennoiksi, käynnistää kaikki ja odottaa sitten jokaista (`waitpid`) |
| `parse_command` | Erottaa uudelleenohjauksen (`>`) ja pilkkoo komennon sanoiksi (`strsep`), tarkistaa syntaksivirheet |
| `run_builtin` | Sisäänrakennetut komennot `exit`, `cd` ja `path` |
| `find_executable` | Etsii ohjelman hakupolun hakemistoista (`access(..., X_OK)`) |
| `launch` | `fork`, lapsessa uudelleenohjaus (`open` + `dup2` stdoutille ja stderrille) ja `execv` |
| `error_msg` | Virheilmoitus stderriin `write`-kutsulla |

## Ominaisuudet

- **Komennot parametreineen.** Vaihteleva määrä välilyöntejä ja sarkaimia sallitaan. Ohjelma etsitään hakupolusta, joka on aluksi `/bin`. `system()`-funktiota ei käytetä.
- **Sisäänrakennetut komennot.** `exit` (parametrit ovat virhe), `cd hakemisto` (tasan yksi parametri, `chdir`-virhe ilmoitetaan) ja `path [hakemisto ...]` (korvaa koko hakupolun; tyhjällä hakupolulla vain sisäänrakennetut komennot toimivat).
- **Uudelleenohjaus.** `komento > tiedosto` ohjaa sekä stdoutin että stderrin tiedostoon ja tyhjentää vanhan tiedoston. `>` ei vaadi välilyöntejä.
- **Rinnakkaiset komennot.** `cmd1 & cmd2 args & cmd3` käynnistää kaikki komennot ennen kuin yhtäkään odotetaan. Tyhjät osat (esim. pelkkä `&` tai `&` rivin lopussa) ohitetaan.
- **Virheilmoitukset.** Jokaisesta virhetyypistä on oma ilmoitus, ja kaikki tulostetaan stderriin. Virheen jälkeen tulkki jatkaa normaalisti. Jos tulkki käynnistetään useammalla kuin yhdellä tiedostolla tai batch-tiedostoa ei voi avata, se lopettaa paluuarvolla 1.

| Virhetilanne | Ilmoitus |
| --- | --- |
| `exit 1` | `wish: exit: takes no arguments` |
| `cd` tai `cd a b` | `wish: cd: expected exactly one argument, got N` |
| `cd /eiole` | `wish: cd: /eiole: No such file or directory` |
| Komentoa ei löydy | `wish: eiole: command not found` (tyhjällä hakupolulla lisätieto `path is empty`) |
| `ls >` | `wish: redirection: missing output file` |
| `ls > a b` | `wish: redirection: exactly one output file allowed` |
| `ls > a > b` | `wish: redirection: only one '>' operator allowed` |
| `> tiedosto` | `wish: redirection: no command before '>'` |
| Tulostiedostoa ei voi avata | `wish: cannot open output file 'nimi': syy` |
| `./wish a b` | `wish: usage: ./wish [batchfile]` |
| Batch-tiedostoa ei voi avata | `wish: cannot open batch file 'nimi': syy` |

## Testaus

- OSTEP-projektin testit 1–22 (`wish-std`): kaikki läpi. Testit kattavat virheelliset cd- ja exit-kutsut, hakupolun, uudelleenohjauksen virheet, eratilan, vaihtelevat välilyönnit, rinnakkaiset komennot ja tyhjät komennot.
- valgrind --leak-check=full: ei virheitä eikä vuotoja.

Esimerkkiajot: ajoesimerkki.txt.

## Rajoitukset

Putkia (`|`), syötteen uudelleenohjausta (`<`), lainausmerkkejä ja ympäristömuuttujia ei tueta, koska ne eivät kuulu tehtävänantoon.
