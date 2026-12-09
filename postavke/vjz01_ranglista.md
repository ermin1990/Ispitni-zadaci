# Zadatak 1 (vježbe) — Rang-lista studenata s više komponenti rezultata

> Procijenjeno vrijeme rada: 60 minuta
> Koristi: niz struktura, `unesi(&s)` obrazac, sortiranje CIJELE strukture,
> `strcmp` za leksikografsko poređenje, prosjek

## Priča

Učitati ime, prezime i tri aktivnosti za svakog studenta. Podaci koji
pripadaju jednom studentu **moraju ostati povezani i nakon sortiranja**
(obo je zato C struktura!). Rang-lista prema ukupnim bodovima, a pri
jednakom zbiru prednost određuje **prezime i ime leksikografski**.

## Zahtjevi

- Definisati strukturu `Student` s tekstualnim i cjelobrojnim poljima
- Provjeriti bodove aktivnosti u rasponima: **0–20, 0–30, 0–50**
- Sortirati **cijele strukture** po zbiru opadajuće, zatim po prezimenu
  i imenu leksikografski
- Ispisati rang listu i **prosjek ukupnih bodova grupe**

## Ulazni podaci i pravila

- Unose se n (od 1 do 50) i po studentu: ime, prezime, tri broja bodova
- Ime i prezime su odvojeni tokeni do 20 znakova (→ `scanf("%s", ...)` ili
  `%19s` — ovdje su tokeni, ne cijeli red!)
- Za jednaka pravila zadržati raniji unos
- **Ne sortirati samo niz zbirovih bodova odvojeno od ostalih podataka**
  (klasična greška: sortirajte niz i izgubite vezu s imenima!)

## Kontrolni primjer

```
Ulaz:  2
       Boris Bosic 15 20 30
       Ana Ilic 20 25 40

Izlaz: 1 Ana Ilic 85
       2 Boris Bosic 65
       Prosjek: 75.00
```

## Raspad na korake

1. Struktura:
   ```c
   struct Student {
       char ime[21];
       char prezime[21];
       int a1, a2, a3;   /* 0-20, 0-30, 0-50 */
       int ukupno;
   };
   ```
2. Unos: petlja po `n` studenata — ime/prezime kao tokeni, bodovi uz
   provjeru raspona (ponavljati pogrešan unos)
3. `ukupno = a1 + a2 + a3` upisati u strukturu
4. Sortiranje cijelih struktura (npr. `struct Student temp` za zamjenu):
   - primarno: `ukupno` opadajuće (`>`)
   - sekundarno pri jednakom zbiru: `strcmp(prezime)` pa `strcmp(ime)`
     **uzlazno** (manji leksikografski je bolji)
   - STABILNOST: pri potpunoj jednakosti zadržati raniji unos (i `>` i
     `strcmp` vraćaju 0 → ne mijenjaj)
5. Ispis rang liste: pozicija, ime, prezime, ukupno
6. Prosjek grupe: zbir svih ukupno / n → `%.2f`

## Veza s našim vježbama

- `unesi(&s)` obrazac → v09
- `struct student *` i poredjenje kroz `->` → v10
- zamjena dvije strukture kroz temp → v02, ali s `struct` umjesto `int`
- `strcmp(a, b)` — vraća `< 0` ako je `a` ranije u abecedi, `0` ako jednaki,
  `> 0` ako kasnije (treba `#include <string.h>`)
