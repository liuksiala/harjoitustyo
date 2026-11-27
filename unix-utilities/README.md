# Project 2: Unix Utilities

Neljä yksinkertaista Unix-työkalua: my-cat, my-grep, my-zip ja my-unzip.

Kääntäminen: `make` (jokainen ohjelma omasta .c-tiedostostaan, gcc -Wall -Werror -g).

## my-cat

`./my-cat tiedosto1 [tiedosto2 ...]` tulostaa tiedostot järjestyksessä. Tiedostot luetaan `fgets`-funktiolla 4096 tavun paloissa, joten pitkätkin rivit tulostuvat oikein.

- Ei tiedostoja: lopettaa paluuarvolla 0.
- Tiedostoa ei voi avata: `my-cat: cannot open file`, paluuarvo 1. Siihen asti annetut tiedostot on jo tulostettu.

## my-grep

`./my-grep hakusana [tiedosto ...]` tulostaa rivit, joilla hakusana esiintyy (`strstr`, kirjainkoko merkitsee).

- Rivit luetaan `getline`-funktiolla, joten rivin pituutta ei ole rajoitettu.
- Ilman tiedostoja luetaan stdiniä.
- Ei parametreja: `my-grep: searchterm [file ...]`, paluuarvo 1.
- Tiedostoa ei voi avata: `my-grep: cannot open file`, paluuarvo 1.
- Tyhjä hakusana tunnistaa kaikki rivit (tehtävänanto sallii tämän).

## my-zip ja my-unzip

Run-length-koodaus (RLE): jokainen peräkkäisten samojen merkkien jakso tallennetaan **5 tavun tietueena**: 4-tavuinen kokonaisluku (`int32_t`, kirjoitetaan binäärinä `fwrite`-funktiolla) ja merkki yhtenä tavuna. Esimerkiksi `aaaaaaaaaabbbb\n` pakkautuu muotoon `0a 00 00 00 61 | 04 00 00 00 62 | 01 00 00 00 0a`.

- `./my-zip tiedosto1 [tiedosto2 ...] > pakattu.z`: tuloste menee aina stdoutiin. Useat tiedostot pakataan yhdeksi virraksi, eli jakso voi jatkua tiedoston rajan yli. Tieto alkuperäisistä tiedostoista katoaa, kuten tehtävänanto edellyttää.
- `./my-unzip pakattu.z [...]` lukee tietueita `fread`-funktiolla ja tulostaa jokaisen merkin n kertaa.
- Ei parametreja: `my-zip: file1 [file2 ...]` tai `my-unzip: file1 [file2 ...]`, paluuarvo 1.
- Vajaa tietue (pituus ilman merkkiä) tunnistetaan, ja my-unzip ilmoittaa vioittuneesta tiedostosta.

Toimivuuden tarkistus: `./my-zip GPL-3 > gpl.z && ./my-unzip gpl.z | cmp - GPL-3` ei löydä eroja.

## Testaus

OSTEP-projektin testit (wcat, wgrep, wzip, wunzip; nimet vaihdettu muotoon my-*): my-cat 7/7, my-grep 7/7, my-zip 6/6, my-unzip 6/6. valgrind: ei virheitä eikä vuotoja.

Esimerkkiajot: ajoesimerkki.txt.
