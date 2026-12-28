Project 2: Unix utilities

Tämä projekti on toteutettu osana Käyttöjärjestelmät ja systeemiohjelmointi -kurssia. Projektin tavoitteena oli tutustua 
Unix-komentorivityökalujen toteuttamiseen C-kielellä sekä harjoitella tiedostojen käsittelyä, komentoriviargumentteja ja virheenkäsittelyä.

Projektissa toteutettiin neljä erillistä ohjelmaa:
- my-cat: Lukee yhden tai useamman tiedoston ja tulostaa niiden sisällön.
- my-grep: Etsii annetun hakusanan sisältävät rivit tiedostoista tai standardisyötteestä.
- my-zip: Pakkaa yhden tai useamman tiedoston RLE-menetelmällä (Run-Length Encoding).
- my-unzip: Purkaa RLE-menetelmällä pakatut tiedostot takaisin alkuperäiseen muotoon.

Ohjelmat voidaan kääntää GCC-kääntäjällä seuraavilla komennoilla:

gcc -Wall -Werror -std=c11 my-cat.c -o my-cat
gcc -Wall -Werror -std=c11 my-grep.c -o my-grep
gcc -Wall -Werror -std=c11 my-zip.c -o my-zip
gcc -Wall -Werror -std=c11 my-unzip.c -o my-unzip


Ohjelmien käyttö

my-cat
Tulostaa yhden tai useamman tiedoston sisällön:

```bash
./my-cat input.txt
./my-cat file1.txt file2.txt
```

my-grep
Etsii hakusanaa sisältävät rivit. Haku erottaa isot ja pienet kirjaimet.

```bash
./my-grep hello input.txt
./my-grep hello file1.txt file2.txt
```
Ohjelma voi lukea syötettä myös standardisyötteestä:
```bash
echo "hello world" | ./my-grep hello
```

my-zip
Pakkaa tiedostojen sisällön RLE-menetelmällä. Pakattu data kirjoitetaan binäärimuodossa standarditulosteeseen.

```bash
./my-zip input.txt > compressed.z
./my-zip file1.txt file2.txt > combined.z
```

my-unzip
Purkaa pakatun tiedoston sisällön standarditulosteeseen:

```bash
./my-unzip compressed.z > restored.txt
```

Ohjelmat käännettiin ja testattiin Ubuntu Linux -ympäristössä. Testauksessa tarkistettiin seuraavat ominaisuudet:

- Yhden ja useamman tiedoston käsittely.
- Hakusanan tunnistaminen ja kirjainkoon erottelu.
- Standardisyötteen käsittely ja pitkien rivien lukeminen.
- RLE-pakkaus ja pakattujen tiedostojen purkaminen.
- Tyhjien tiedostojen ja binääridatan käsittely.
- Virheilmoitukset ja ohjelmien paluuarvot.

Pakkaamisen ja purkamisen toimivuutta tarkistettiin vertaamalla alkuperäisiä ja purettuja tiedostoja cmp -komennolla. Onnistuneessa vertailussa tiedostot olivat identtisiä.

Toteutukseen liittyviä huomioita:

Ohjelmat on toteutettu C-kielellä käyttäen standardikirjaston tiedostonkäsittelyfunktioita. 
my-grep hyödyntää getline() -funktiota, jonka avulla voidaan käsitellä myös pitkiä rivejä ilman kiinteää rivipituuden rajoitusta.

Pakkaus perustuu RLE-menetelmään, jossa peräkkäiset samanlaiset merkit tallennetaan neljän tavun kokonaislukuna ja yhtenä merkkinä.
Pakkaus jatkuu tiedostorajojen yli, jos ohjelmalle annetaan useita tiedostoja.
