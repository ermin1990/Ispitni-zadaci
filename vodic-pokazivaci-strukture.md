# Vodič: pokazivači i strukture — kad, gdje, kako i zašto

Kompletna lekcija za utvrdjivanje gradiva. Čitaj redom, uz otvoren kod
vježbi `v01–v10` (svaki koncept ima vežbu koju si već radio).

---

## 1. Memorija: svaka varijabla je kutija sa adresom

Kad napišeš `int x = 5;`, u memoriji postoji kutija koja:
- ima **sadržaj** (broj 5)
- ima **adresu** (gdje fizički stoji, npr. `0000005CA6DFFB64`)

```c
int x = 5;
printf("%d", x);            /* 5    — sadržaj */
printf("%p", (void*)&x);    /* adresa — GDJE stoji */
```

**Zašto me zanima?** Funkcije u C-u primaju KOPIJE. Bez adresa bi funkcija
radila na kopiji i nikad ne dirala tvoje podatke. Adresa = način da
funkcija dođe do PRAVE kutije.

---

## 2. Pokazivač: kutija koja čuva adresu

```c
int x = 5;
int *p = &x;      /* p je kutija u kojoj leži adresa od x */
```

Dva znaka, dva pitanja — cijela magija:

| Znak | Značenje | Primjer |
|---|---|---|
| `&` | "gdje stoji?" → adresa | `&x` |
| `*` (u korištenju) | "idi tamo" → sadržaj | `*p` |
| `*` (u deklaraciji) | "ovo je kutija za adresu" | `int *p` |

```c
*p = 10;              /* upisi 10 NA adresu koju p pamti → x je 10 */
printf("%d", *p);     /* procitaj sadržaj preko adrese */
```

**Ključno:** `p` = adresa. `*p` = ono što je tamo. Promjena kroz `*p`
mijenja `x`, iako linija `x = ...` nigdje ne postoji.

**Vježba:** v01

---

## 3. Pokazivač + funkcija: kako funkcija mijenja tvoje podatke

Funkcija prima KOPIJE parametara. Da bi mijenjala original, mora dobiti
**adresu**:

```c
void zamijeni(int *a, int *b) {
    int temp = *a;   /* čitam sadržaj preko adrese */
    *a = *b;
    *b = temp;
}

/* poziv: */
zamijeni(&a, &b);    /* šaljem ADRESE */
```

**Zašto ovo postoji?** Jedan `return` vraća SAMO JEDNU vrijednost. Kad
funkcija treba da "vrati" više njih (rezultat i ostatak, unesene podatke,
brojače...) — upisuje ih kroz adrese.

| Želiš | Parametar | Poziv |
|---|---|---|
| funkcija UPISUJE u tvoju varijablu | `int *` | `f(&x)` |
| funkcija samo ČITA malu vrijednost | `int` (kopija) | `f(x)` |
| funkcija samo čita veliku strukturu | `const struct X *` | `f(&s)` |

**Zlatno pravilo:** funkcija MORA upisati → pokazivač. Samo čita → kopija.

**Vježbe:** v02, v03, v04

---

## 4. Niz je već adresa (bez `&`!)

```c
int izvor[100];

upisiIzvor(izvor, n);      /* niz ide BEZ & */
scanf("%d", &izvor[i]);    /* ali JEDAN ELEMENT ide uz & */
```

- **cijeli niz** = adresa svog prvog elementa → bez `&`
- **element** `izvor[i]` = običan broj → uz `&` u `scanf`
- isto vrijedi za stringove: `scanf("%19s", ime);` — bez `&`

Dokaz: `printf("%p", izvor);` i `printf("%p", (void*)&izvor[0]);` — iste adrese.

---

## 5. Pokazivači koji hodaju kroz niz

Pokazivač može **stajati pred nekom kućom u ulici** i pomjerati se:

```c
int *pn = izvor;    /* stoji pred kućom 0 */
*pn = 7;            /* upis u trenutnu kuću */
pn++;               /* korak na sljedeću kuću (int: +4 bajta → 1 element!) */
```

`izvor + i` je isto što `&izvor[i]`; `*(izvor + i)` je isto što `izvor[i]`.

**Triumf zadatka "razdvajanje":**

```c
*pn++ = x;          /* upiši GDJE STOJI, pa korak dalje */
```

Kutija se puni bez da znaš unaprijed koliko ima elemenata — pokazivač je
uvijek na sljedećem slobodnom mjestu. A broj upisanih:

```c
return pn - negativni;   /* razlika adresa = broj elemenata (ne bajtova!) */
```

**Vježba:** z9 razdvajanje

---

## 6. Struktura: grupa povezanih podataka (kutija sa odjeljcima)

```c
struct Student {
    char ime[21];
    int  a1, a2, a3;
    int  ukupno;
};

struct Student s;      /* prava kutija u mainu */
s.a1 = 15;             /* pristup polju: TOČKA */
strcpy(s.ime, "Boris");/* tekst se NE dodjeljuje sa = → strcpy */
```

**Zašto struktura?** Zato da podaci jednog studenta **ne putuju odvojeno**.
Kad sortiraš strukture, ime putuje s bodovima — nikad se ne razdvoje.
Ovo je tačno traženo u zadatku rang-lista: "podaci moraju ostati povezani".

---

## 7. Struktura kroz pokazivač: točka → strijela

```c
void unesiStudenta(struct Student *s) {
    scanf("%19s", s->ime);        /* strijela: kroz pokazivač */
    scanf("%d", &s->a1);          /* & uz broj — kao i uvijek */
}

/* poziv: */ unesiStudenta(&s);
```

| `s` je | Pristup | Primjer |
|---|---|---|
| struktura | točka | `s.a1` |
| pokazivač na strukturu | strijela | `s->a1`, adresa polja: `&s->a1` |

**Osnovni obrazac ispitnih zadataka:**

```c
struct Student s;
unesiStudenta(&s);   /* unos kroz pokazivač (upisuje) */
ispisiStudenta(s);   /* ispis po vrijednosti (samo čita → kopija) */
```

**Vježbe:** v08, v09

---

## 8. Niz struktura: fioka po student

```c
struct Student grupa[50];       /* 50 kutija u redu */

unesiStudenta(&grupa[i]);       /* adresa i-te fioke → jedan po jedan */

studentiView(grupa, n);         /* CIJELA grupa → unutra s[i].ime (točka!) */
```

| Kada | Šalješ | Unutra radiš |
|---|---|---|
| funkcija radi s JEDNOM strukture | `&grupa[i]` | `s->polje` |
| funkcija hoda kroz cijelu grupu | `grupa` | `s[i].polje` |

**Kapacitet vs logička dužina:**

```
grupa[50]   →  rezervisano 50 (fiksno, uvijek)
n           →  koliko se stvarno koristi
petlje idu do n, NIKAD do 50
```

---

## 9. Sortiranje struktura: bubble skeleton (uvijek isti)

```c
void zamijeni(struct Student *a, struct Student *b) {
    struct Student temp = *a;   /* CIJELA fioka se kopira */
    *a = *b;
    *b = temp;                  /* temp bez * — kutija, ne adresa! */
}

for (int i = 0; i < n - 1; i++)             /* prolazi: n-1 */
    for (int j = 0; j < n - 1 - i; j++)     /* parovi: n-1-i (kraj je siguran) */
        if (USLOV)                          /* ← sva logika zadatka */
            zamijeni(&a[j], &a[j+1]);
```

Tabela uslova (to je JEDINO što se mijenja po zadatku):

| Zadatak traži | Uslov |
|---|---|
| uzlazno | `a[j] > a[j+1]` |
| opadajuće (rang lista) | `a[j] < a[j+1]` |
| pri jednakosti raniji unos ostaje | uslov je STROG (`<`/`>`) — jednakost ne mijenja |
| leksikografski | `strcmp(x, y) > 0` → zamijeni (y ide ispred) |

**Zamjena ide po cijeloj strukturi** — zato se podaci ne razdvoje.
Nikad ne sortiraj odvojene nizove (bodove bez imena)!

---

## 10. strcmp — poređenje teksta

`strcmp` NE vraća tačno razliku, samo KONAC:

```c
strcmp("Ana", "Boris")   →  negativno  (Ana je ranije u abecedi)
strcmp("Boris", "Boris") →  0          (jednaki)
strcmp("Boris", "Ana")   →  pozitivno
```

- treba `#include <string.h>`
- uzlazno po abecedi: manji ranije → zamijeni kad je `strcmp(a, b) > 0`
- tekst se NE poređi sa `==` ni `<`

---

## 11. Najčešće greške (i kako ih prepoznati)

| Greška | Simptom | Popravka |
|---|---|---|
| `scanf("%d", s->a1)` bez `&` | program puše pri unosu | `&s->a1` |
| `scanf("%d ", ...)` razmak u formatu | scanf "zaglavi" čekajući još | obriši razmak POSLIJE `%d` |
| `upisiIzvor(&izvor, n)` | upozorenje o tipu pokazivača | niz bez `&` |
| `int temp = sj;` u zamijeni | pointer u int; ništa se ne mijenja | `struct Student temp = *a;` |
| `*sjj = *temp;` | temp nije pokazivač | `*sjj = temp;` |
| `if (true)` s pokazivačem | uvijek tačno; puca na 0 | `if (p != 0)` |
| ispis petljom do kapaciteta (100) | smeće u ispisu | petlja do logičke dužine |
| uslov `>0` a treba `<0` | nula završi u pogrešnoj grupi | čitaj postavku doslovno |
| poziv funkcije prije njezine definicije | "undeclared" | definicija iznad ili prototip |
| sortiran odvojenih nizova | imena i bodovi se razdvoje | sortiraj cijele strukture |

---

## 12. Šta dodatno ponoviti (iz priručnika)

1. **Formateri:** `%d` int, `%lf` double u scanf, `%.2f` double u printf,
   `%p` + `(void*)` adresa, `%%` procenat, `%02d` dvije cifre
2. **Stringovi:** niz znakova s `'\0'`, `strcpy` vs `=`, `%s` čita do
   razmaka, `" %19[^\n]"` čita cijeli red
3. **Cjelobrojna aritmetika:** `/` i `%`, zaokruživanje naviše
   `(x + y - 1) / y`, realno dijeljenje s `100.0`
4. **Tipovi:** kada `int`, kada `double` (novac!), kada `long long`
   (proizvodi/površine), feningi kao int
5. **Jedinice kao trik za formule:** KM + KM, l × KM/l = KM, KM/osoba,
   osoba × KM/osoba — sabiraju se iste jedinice, množenjem se iskrati jedna

---

## 13. Kako znaš da si spreman

- [ ] v01–v10 radiš iz prve, bez greške u `&` / `*` / `->` / `.`
- [ ] Znaš objasniti ZAŠTO unos ide kroz pokazivač, a ispis kopijom
- [ ] Znaš nacrtati memoriju: kutija x, adresa, pokazivač na nju
- [ ] Napišeš bubble sort za bilo koji uslov iz tabele iz stavke 9
- [ ] Z9 razdvajanje napišeš sa `*pn++` i `pn - start`
- [ ] Rang-lista radi: unos, zbir, sort cijelih struktura, strcmp, prosjek
- [ ] `gcc -Wall -Wextra` čist na svemu

Ako su svi kvadratići popunjeni — ispitni zadaci 1–15 su ti rutina.
