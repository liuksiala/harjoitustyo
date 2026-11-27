# wish = tarkat virheilmoitukset, wish-std = tehtavanannon vakioilmoitus (OSTEP-testit)
CC = gcc
CFLAGS = -Wall -Werror -g

all: wish wish-std

wish: wish.c
	$(CC) $(CFLAGS) -o wish wish.c

wish-std: wish.c
	$(CC) $(CFLAGS) -DSTANDARD_ERRORS -o wish-std wish.c

clean:
	rm -f wish wish-std

.PHONY: all clean
