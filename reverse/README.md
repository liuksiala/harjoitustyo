# Project 1: reverse

Tulostaa syötteen rivit käänteisessä järjestyksessä.

```
./reverse                       # stdin -> stdout
./reverse input.txt             # tiedosto -> stdout
./reverse input.txt output.txt  # tiedosto -> tiedosto
```

Kääntäminen: `make` (gcc -Wall -Werror -g).

## Toteutus

1. Rivit luetaan `getline()`-funktiolla. Se varaa ja tarvittaessa kasvattaa puskurin itse, joten rivin pituutta ei ole rajoitettu.
2. Jokainen rivi kopioidaan omaan muistialueeseensa ja lisätään linkitetyn listan **alkuun**. Lista toimii siis pinona, ja kun se käydään läpi alusta loppuun, rivit tulevat valmiiksi käänteisessä järjestyksessä. Tiedoston pituutta ei ole rajoitettu, koska jokainen rivi varataan dynaamisesti.
3. Jos syötteen viimeiseltä riviltä puuttuu rivinvaihto, se lisätään tulostuksessa, jotta rivit eivät liimaudu yhteen.
4. Lopuksi kaikki muisti vapautetaan ja tiedostot suljetaan.

## Oletukset ja virhetilanteet

| Tilanne | Toiminta | Paluuarvo |
| --- | --- | --- |
| Liikaa parametreja | `usage: reverse <input> <output>` stderriin | 1 |
| Tiedostoa ei voi avata | `error: cannot open file 'nimi'` stderriin | 1 |
| Syöte ja tuloste ovat sama tiedosto | `Input and output file must differ` stderriin | 1 |
| malloc epäonnistuu | `malloc failed` stderriin | 1 |
| Pitkä rivi tai pitkä tiedosto | Ei rajoitusta (getline + linkitetty lista) | 0 |

Sama tiedosto tunnistetaan nimen lisäksi vertaamalla `stat()`-kutsun palauttamia laite- ja i-solmunumeroita (`st_dev`, `st_ino`). Näin myös kova linkki tai eri tavalla kirjoitettu polku (esim. `./a.txt` ja `a.txt`) tunnistetaan samaksi tiedostoksi. Tarkistus tehdään ennen tulostiedoston avaamista, koska `fopen(..., "w")` tyhjentäisi tiedoston.

## Testaus

- OSTEP-projektin testit 1–7 (liikaa parametreja, puuttuva syöte, avaamaton tuloste, sama nimi, kova linkki, tavallinen kääntäminen, stdin): kaikki läpi. Testien odotetut virheilmoitukset vaihdettiin Moodlen tehtävänannon mukaisiksi.
- 2 000 000 merkin rivi ja 2 000 000 rivin tiedosto: toimivat.
- valgrind --leak-check=full: ei virheitä eikä vuotoja.

Esimerkkiajot: ajoesimerkki.txt.
