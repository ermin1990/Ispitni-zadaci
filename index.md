---
layout: default
title: C — pokazivači i strukture (vodič)
---

# C — pokazivači i strukture

Vodič + vježbe za ovladavanje pokazivačima i strukturama u jeziku C,
napravljen kroz rješavanje ispitnih i laboratorijskih zadataka.

## 🎮 Interaktivna stranica

**[Otvori interaktivnu stranicu](interaktivna.html)** — klik-korak simulacije:

- memorija i pokazivači (gradi program klik po klik, gledaj kutije)
- funkcije: kopije vs adrese (isti poziv, dva ishoda)
- struktura: točka vs strijela
- niz struktura (fioka po student)
- sortiranje animirano korak po korak
- kviz sa objašnjenjima

## Šta ovdje ima

- **[Vodič: pokazivači i strukture](vodic-pokazivaci-strukture.md)** —
  kompletna lekcija: kutije i adrese, `&` i `*`, funkcije koje mijenjaju
  podatke, nizovi kao adrese, strukture, `->`, niz struktura, bubble sort,
  `strcmp`, tabela najčešćih grešaka i checklist spremnosti

- **[Vježbe v01–v10](vjezbe-pokazivaci-strukture.md)** — mini-zadaci s
  očekivanim ispisima i pomoćima (bez rješenja)

- **`zadaci/`** — urađena rješenja: v01–v10, Z9 razdvajanje, rang-lista...

## Preporučeni redoslijed učenja

1. Pročitaj vodič (stavke 1–5: pokazivači na brojeve)
2. Uradi vježbe v01–v04
3. Vodič stavke 6–7 (strukture), pa vježbe v05–v09
4. Vodič stavke 8–10 (niz struktura, sortiranje), pa v10 i z9
5. Rang-lista kao završni ispit razumijevanja

## Kako kompajlirati

```bat
gcc -Wall -Wextra -std=c11 zadaci\v01.c -o zadaci\v01.exe
zadaci\v01.exe
```
