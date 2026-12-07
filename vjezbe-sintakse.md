# Vježbe sintakse — pokazivači i strukture

Mini-zadaci za utvrđivanje sintakse PRIJE ispitnih zadataka.
Radi ih redom, svaku u novom `.c` fajlu (`vjezbe/v01.c`, `v02.c`...).
Kompajliraj uvijek: `gcc -Wall -Wextra -std=c11 v01.c -o v01.exe`

Pravilo: prvo napiš SVOJE rješenje, pa tek onda traziš provjeru.

---

## Pokazivači (bez struktura)

### v01 — Adresa i dereferenciranje
Deklariši `int x = 5;` i pokazivač `int *p` koji pokazuje na `x`.
Ispiši: `x`, adresu `x` (`%p`, koristi `(void*)&x`), ono što je u `*p`.
Zatim kroz `*p` promijeni `x` na 10 i opet ispiši `x`.
**Očekivano:** `5`, neka adresa, `5`, pa `10`.

### v02 — Zamjena dvije varijable
Napiši funkciju `void zamijeni(int *a, int *b)` koja zamijeni vrijednosti.
U `main` testiraj na `int a = 3, b = 7;` i ispiši prije/poslije.
**Provjeri da razumiješ:** zašto `zamijeni(a, b)` NE bi radilo? (kompajler
bi ti čak dao upozorenje — pročitaj ga!)

### v03 — Funkcija vraća dvije vrijednosti
Napiši funkciju `void razdijeli(int a, int b, int *koliko, int *ostatak)`
koja upisuje rezultat cjelobrojnog dijeljenja i ostatak.
U `main` pozovi za `17` i `5` → ispis `3` i `2`.

### v04 — Pokazivač na double
Ista logika kao v01, ali s `double`: unos cijene, funkcija
`void povecaj(double *cijena, double procenat)` koja podigne cijenu za procenat.
Ispiši staru i novu cijenu s `%.2f`.

---

## Strukture (bez pokazivača)

### v05 — Prva struktura
Definiši `struct student { char ime[20]; int godina; double prosjek; }`.
U `main` napravi jednu varijablu, upiši podatke ručno (bez unosa) i ispiši.
**Očekivano ispis:** `Amina, 2. godina, prosjek 8.75`

### v06 — Struktura + unos
Ista struktura, ali podatke unesi sa tastature (`scanf(" %19[^\n]", ...)` za ime).
Ključna zamka: `scanf("%d", &s.godina)` ima `&` — struktura NIJE pokazivač.

### v07 — Struktura kao argument
Funkcija `void ispisi(struct student s)` koja prima strukturu po vrijednosti
i ispisuje je. Pozovi je za dvije različite varijable.

---

## Struktura + pokazivač (ono što koriste ispitni zadaci)

### v08 — Promjena kroz pokazivač
Funkcija `void napuniGodinu(struct student *s, int g)` koja postavi godinu.
U `main`: `struct student s; ... napuniGodinu(&s, 3);` pa ispis.
**Provjeri:** koristiš `s.godina = g;` u funkciji (bez `&` — `s` JE već adresa).

### v09 — Unos kroz pokazivač
Funkcija `void unesi(struct student *s)` koja učitava ime, godinu i prosjek
sa tastature. U `main` samo: `struct student s; unesi(&s); ispisi(s);`
Ovo je SRŽ tvoje tehnike — `p->ime`, `&p->godina`, pa poslije po vrijednosti u ispis.

### v10 — Dva studenta, provjera ko je bolji
Napravi dva studenta, unesi ih kroz v09 funkciju,
pa napiši `struct student *bolji(struct student *a, struct student *b)`
koja vraća ADRESU onog s većim prosjekom.
Ispis: `Bolji je: <ime> (prosjek 8.90)`.
**Zamka za razmisliti:** šta vraća funkcija kad su prosjeci jednaki?

---

## Kako znaš da si spreman za ispitne zadatke

- v09 radi iz prve, bez greške u `&` / `->` / `.`
- Znaš objasniti: zašto unos ide kroz pokazivač, a ispis po vrijednosti
- `gcc -Wall -Wextra` je čist na svih 10 vježbi

Tek onda vraćamo se na Zadatak 1 i dalje — tada ti struktura+pokazivač
u ispitnom zadatku neće biti prepreka, nego alat.
