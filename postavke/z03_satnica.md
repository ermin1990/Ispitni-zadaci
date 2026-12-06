# Zadatak 03 — Satnica terenske ekipe

> Oblast: **Osnove** | Pozicija: 3 od 30
> Trikovi: minute kao cjelobrojna jedinica vremena, `%` i `/` za razbijanje
> vremena, `%02d` za ispis s dvije cifre

## Priča

Terenska ekipa u jednom danu obavlja putovanje, pregled lokacije i povratak.
Napraviti vremenski plan **bez kalendarskih biblioteka**, koristeći minute
i cjelobrojnu aritmetiku.

## Podaci i ograničenja

- Sat polaska: 0–23, minute polaska: 0–59
- Trajanje svake od tri etape (odlazak, pregled, povratak): 1–600 min
- Pauza nakon prve i druge etape: 0–120 min (ista vrijednost se primjenjuje dva puta)
- Ulazni podaci su ispravni — nema provjere raspona

## Stavke

### 1. Početak u minutama
Učitati sat i minute polaska, trajanje odlaska, pregleda i povratka,
te trajanje jedne pauze (primjenjuje se dva puta).
Pretvoriti vrijeme polaska u broj minuta od početka prvog dana.

### 2. Završeci etapa
Izračunati vrijeme završetka odlaska, zatim završetka pregleda nakon
prve pauze i završetka povratka nakon druge pauze.
Sve međurezultate čuvati kao ukupan broj minuta od početka prvog dana.

### 3. Prikaz vremena
Za svaki završetak izračunati broj proteklih dana, sat i minute.
Dan polaska označiti brojem **0**.
Vrijeme ispisati u obliku `dan 1, 02:05`, uz dvije cifre za sat i minute.

### 4. Rad i odmori
Izračunati ukupno trajanje angažmana, zbir trajanja etapa i zbir pauza.
Trajanja prikazati kao broj sati i preostalih minuta,
te provjeru da zbir etapa i pauza odgovara ukupnom trajanju.

### 5. Udio pregleda
Izračunati procentualni udio pregleda u ukupnom trajanju angažmana.
U završnoj tabeli ispisati polazak, tri završetka, ukupno trajanje
i udio pregleda. Za procenat koristiti realno dijeljenje.

## Kontrolni primjer

```text
Polazak:    22:30
Odlazak:    90 min
Pregled:   120 min
Povratak:   60 min
Pauza:      15 min (x2)

Završetak odlaska:  dan 1, 00:00
Završetak pregleda: dan 1, 02:15
Završetak povratka: dan 1, 03:30

Angažman: 5 h 0 min
Udio pregleda: 40.00%
```

## Napomene za rješenje

- Sve vrijeme čuvamo u minutama (`int`) i razbijamo tek pri ispisu:
  `sat  = minute / 60 % 24`, `min = minute % 60`, `dan = minute / 60 / 24`
- Broj dana raste ako polazak + etape pređu ponoć (ovdje: 22:30 + 90 min)
- `%02d` ispisuje cijeli broj s vodećom nulom: `printf("%02d:%02d", sat, min)`
- Udio pregleda je `double`: `100.0 * pregled / ukupno` (realno dijeljenje!)
