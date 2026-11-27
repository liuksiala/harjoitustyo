# CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi – harjoitustyö

Tekijä: Vili Liuksiala, LUT-yliopisto, syksy 2026

Repossa on kolme miniprojektia OSTEP-kirjan projektivarastosta (github.com/remzi-arpacidusseau/ostep-projects):

| Kansio | Projekti | Ohjelmat |
| --- | --- | --- |
| reverse/ | Project 1: Warmup to C and Unix programming | reverse |
| unix-utilities/ | Project 2: Unix Utilities | my-cat, my-grep, my-zip, my-unzip |
| wish/ | Project 3: Unix Shell | wish |

Jokaisessa kansiossa on oma README.md, jossa kerrotaan kääntäminen, käyttö, toteutuksen rakenne, testaus ja tunnetut rajoitukset, sekä Makefile.

## Kääntäminen ja testaus

Vaatimukset: Linux, gcc ja make. Kaikki ohjelmat kääntyvät lipuilla -Wall -Werror ilman varoituksia.

```
cd reverse && make && cd ..
cd unix-utilities && make && cd ..
cd wish && make && cd ..
```

Ohjelmat on testattu OSTEP-projektien omilla testeillä (tester/run-tests.sh) ja valgrindilla (ei muistivirheitä eikä vuotoja). Testitulokset ovat projektikansioiden README-tiedostoissa.

## Lähteet

- Arpaci-Dusseau, R. H. & Arpaci-Dusseau, A. C. Operating Systems: Three Easy Pieces. https://pages.cs.wisc.edu/~remzi/OSTEP/
- OSTEP-projektien tehtävänannot ja testit: https://github.com/remzi-arpacidusseau/ostep-projects
- Linuxin man-sivut (getline(3), fopen(3), fwrite(3), fork(2), execv(3), waitpid(2), dup2(2), access(2), chdir(2), strsep(3))

Lähteet on merkitty myös lähdekoodin kommentteihin.
