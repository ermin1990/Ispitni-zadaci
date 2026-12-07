# Vježbe: pokazivači i strukture (v01–v10)

Set za samostalno vježbanje. Radi redom — svaka vježba koristi znanje iz
prethodne. Rješenja nisu uključena: cilj je da svako napiše svoje.

Kompajliranje (uvijek s upozorenjima):

```bat
gcc -Wall -Wextra -std=c11 v01.c -o v01.exe
v01.exe
```

---

## KRUG 1 — pokazivači na brojeve

### v01 — Adresa i dereferenciranje

**Zadatak:** deklarisi `int x = 5;`, pokazivač na `x`, ispiši vrijednost `x`,
adresu `x` i vrijednost pročitanu kroz pokazivač. Zatim kroz pokazivač
promijeni `x` na 10 (bez linije `x = 10;`) i opet ispiši.

**Očekivani ispis:**
```
x = 5
*p = 5
adresa preko &x: 0000005CA6DFFB64
adresa preko p:  0000005CA6DFFB64   ← iste adrese!
poslije: x = 10
```

**Pomoći:**
- `&` = "gdje stoji" (daje adresu), `*` = "idi tamo" (daje sadržaj)
- `p` bez zvjezdice = adresa; `*p` = sadržaj na toj adresi
- adresa se ispisuje formatom `%p` uz `(void*)` cast:
  `printf("%p", (void*)&x);`
- promjena kroz pokazivač: `*p = 10;`

---

### v02 — Zamjena dvije varijable kroz funkciju

**Zadatak:** funkcija `zamijeni` prima dva pokazivača na `int` i zamjenjuje
sadržaje. U `main`u: `a = 3`, `b = 7`, ispis prije, poziv, ispis poslije.

**Očekivani ispis:**
```
a=3, b=7
a=7, b=3
```

**Pomoći:**
- u deklaraciji parametara ide `int *ime`
- u tijelu funkcije SVAKO čitanje/pisanje ide kroz zvjezdicu: `*prvi`
- za privremeno čuvanje koristi `int temp`
- u pozivu iz `main`a šalju se adrese: `zamijeni(&a, &b);`
- bez `&` u pozivu funkcija mijenja kopije — `a` i `b` ostaju isti!

---

### v03 — Funkcija upisuje rezultat u dvije kutije

**Zadatak:** `broj = 17`, `djelilac = 5`, te prazne `koliko` i `ostatak`.
Funkcija `razdijeli` upisuje rezultat cjelobrojnog dijeljenja i ostatak.
Ispis prije (0 i 0) i poslije.

**Očekivani ispis:**
```
Koliko=0 | Ostatak=0
Koliko=3 | Ostatak=2
```

**Pomoći:**
- funkcija ne može `return`om vratiti DVIJE vrijednosti — zato rezultat
  upisuje kroz adrese
- parametri koje funkcija SAMO ČITA → obični `int` (kopije, bez `&` u pozivu)
- parametre u koje funkcija UPIŠE → `int *` (uz `&` u pozivu)
- operatori: `/` za cjelobrojno dijeljenje, `%` za ostatak

---

### v04 — Pokazivač na `double`

**Zadatak:** cijena od 100.00 KM. Funkcija `povecaj` podiže cijenu za
zadati procenat: cijenu prima kroz pokazivač (mijenja je), procenat kao
kopiju (samo čita). Ispis prije i poslije.

**Očekivani ispis:**
```
Cijena prije procenta: 100.00
Cijena nakon procenta: 110.00
```

**Pomoći:**
- pokazivač na realan broj: `double *`
- procenat kao kopija: `double procenat` (bez zvjezdice)
- formula: `*cijena = *cijena + *cijena * procenat / 100.0;`
- PAZI zagrade: `(100+100)*10/100 = 20` je GREŠKA,
  `100 + 100*10/100 = 110` je tačno
- dijeljenje s `100.0` (ne `100`) da ostane razlomljeni dio
- ispis `double`: `%.2f`

---

## KRUG 2 — strukture

### v05 — Prva struktura

**Zadatak:** definisi strukturu `student` s tri polja: `ime` (niz od 20
znakova), `godina` (int), `prosjek` (double). U `main`u napravi jednu
varijablu, ručno upiši podatke (Amina, 2, 8.75) i ispiši.

**Očekivani ispis:**
```
Amina, 2. godina, prosjek 8.75
```

**Pomoći:**
- definicija (šablon) ide IZNAD `main`a: `struct student { ... };`
- pravljenje kutije u `main`u: `struct student s;`
- pristup poljima ide TOČKOM: `s.godina = 2;`
- tekst u niz znakova NE MOŽE s `=` — koristi `strcpy(s.ime, "Amina");`
- za `strcpy` treba `#include <string.h>`
- ovdje bez pokazivača — to dolazi tek u v08

---

### v06 — Struktura + unos s tastature

**Zadatak:** ista struktura, ali ime, godina i prosjek se unose s
tastature, pa se ispisuju.

**Očekivani ispis (uz unos Ermin, 1, 7.5):**
```
Unesite ime studenta: Ermin
Unesite godinu studenta: 1
Unesite prosjek studenta: 7.5
Ermin, 1. godina, prosjek 7.50
```

**Pomoći:**
- ime (cijeli red, sa razmacima): `scanf(" %19[^\n]", s.ime);`
  - `%s` uzima samo jednu riječ, `[^\n]` uzima sve do novog reda
  - vodeći razmak preskače zaostali Enter iz prethodnog unosa
- brojevi: `scanf("%d", &s.godina);` i `scanf("%lf", &s.prosjek);`
- KLJUČNA ZAMKA: `&` ide uz BROJEVE, ne uz niz znakova:
  - `&s.godina` — treba, jer broj traži adresu
  - `s.ime` — bez `&`, jer niz već jeste adresa svog početka

---

### v07 — Struktura putuje u funkciju (po vrijednosti)

**Zadatak:** funkcija `ispisi(struct student s)` prima strukturu kao
KOPIJU i ispisuje je. U `main`u dva studenta: prvi se upisuje ručno
(`strcpy` + dodjele), drugi unosi s tastature. Ispisati oba pozivom
funkcije.

**Očekivani ispis:**
```
Amina, 2. godina, prosjek 8.75
Ermin, 1. godina, prosjek 7.50
```

**Pomoći:**
- struktura se šalje kao kopija isto kao `int`: `void ispisi(struct student s)`
- u funkciji se pristupa TOČKOM: `s.ime`, `s.godina` (nema zvjezdica!)
- kopija znači: funkcija ima SOBSTVENU verziju — ako bi je mijenjala,
  original u `main`u ne bi se promijenio (za to ide pokazivač — v08)
- kada funkcija samo ČITA i ispisuje → kopija je dovoljna

---

## Karte za brzo ponavljanje

| Značenje | Zapis |
|---|---|
| adresa varijable | `&x` |
| sadržaj na adresi | `*p` |
| pokazivač na int (deklaracija) | `int *p = &x;` |
| ispis adrese | `printf("%p", (void*)p);` |
| pristup polju strukture | `s.polje` |
| pristup kroz pokazivač na strukturu | `p->polje` |
| adresa polja strukture | `&s.polje` |
| kopija teksta u niz | `strcpy(niz, "tekst");` |
| unos broja | `scanf("%d", &b);` |
| unos double | `scanf("%lf", &d);` |
| ispis double 2 decimale | `printf("%.2f", d);` |
| unos cijelog reda (razmaci) | `scanf(" %19[^\n]", niz);` |

**Zlatno pravilo:**
```
Funkcija MORA upisati u varijablu iz maina?  → pokazivač + & u pozivu
Funkcija samo čita vrijednost?              → kopija, šalje se direktno
```

---

## KRUG 3 — pokazivač na strukturu

### v08 — Promjena strukture kroz pokazivač

**Zadatak:** u `main`u jedan student upisan ručno (Ermin, 1, 7.5), ispis
prije. Funkcija `upisiGodinu(struct student *s, int nova)` prima ADRESU
strukture i novu godinu, i upisuje novu godinu u polje. Poslije poziva
opet ispis — godina je promijenjena, prosjek ostao isti.

**Očekivani ispis:**
```
Ermin, 1. godina, prosjek 8.60
Ermin, 2. godina, prosjek 8.60
```

**Pomoći:**
- parametar je pokazivač na strukturu: `struct student *s`
- u pozivu ide adresa: `upisiGodinu(&s, 2);`
- JEDINA nova stvar: kod pokazivača na strukturu polje se otvara
  STRIJELOM, ne točkom:
  - `s.godine = 2;`  → s je struktura
  - `s->godine = 2;` → s je pokazivač na strukturu
- ako funkciji pošalješ strukturu bez `&`, mijenja kopiju i ništa ne
  promijeni — kao u v02

---

### v09 — Čitav unos kroz pokazivač

**Zadatak:** funkcija `unesi(struct student *s)` radi SAV unos s
tastature (ime, godina, prosjek). Funkcija `ispisi(struct student s)`
ispisuje (kopija, iz v07). U `main`u samo tri linije: deklaracija,
`unesi(&s);`, `ispisi(s);`

**Očekivani ispis (uz unos Ermin, 1, 8.6):**
```
Ermin, 1. godina, prosjek 8.60
```

**Pomoći:**
- ovo je SRŽ tehnike iz ispitnih zadataka: unos kroz pokazivač,
  ispis po vrijednosti
- unutar funkcije sve se pise strijelom:
  - `scanf(" %19[^\n]", s->ime);`   ← BEZ `&`, niz je već adresa
  - `scanf("%d", &s->godine);`      ← uz `&`, broj traži adresu
  - `scanf("%lf", &s->prosjek);`    ← uz `&`, double traži adresu
- zapamti par: `&s->polje` = adresa polja kroz pokazivač

---

### v10 — Funkcija vraća ADRESU (koji je bolji?)

**Zadatak:** dva studenta unesena kroz `upisiStudenta(&s)` iz v09.
Funkcija `bolji(struct student *s1, struct student *s2)` prima dvije
adrese, usporedjuje prosjeke kroz strijelu i VRACA ADRESU onog s vecim
prosjekom; kad su jednaki vraca `0`. U `main`u rezultat se hvata u
`struct student *p` i ispisuje kroz `p->ime`, `p->prosjek`.

**Očekivani ispis (s1 = Amina 8.75, s2 = Ermin 7.5):**
```
Bolji student je:
Amina sa prosjekom od 8.75
```

**Pomoći:**
- tip povratne vrijednosti je pokazivač: `struct student *bolji(...)`
- unutra se vraca adresa koja je vec u parametru: `return s1;`
- `0` kao povratna adresa = "nema rezultata" (NULL, C-idioma)
- u `main`u rezultat hvata istog tipa pokazivac:
  `struct student *p = bolji(&s1, &s2);`
- provjera ide na ADRESU, bez zvjezdice: `if (p != 0)`
  - zvjezdica na `*p` ovdje RUŠI program kad je p jednako 0
  - ne smijes ici na adresu koja ne postoji
- `true`/`false` u C-u NE POSTOJE bez `#include <stdbool.h>`;
  provjera pokazivaca se radi s `if (p)` ili `if (p != 0)`

**Tabela odluke za zvjezdicu (pravilo br. 1):**

| Situacija | Zapis |
|---|---|
| citam/upisujem vrijednost na adresi | `*p` |
| poredim adrese / provjeravam postoji li | `p` (bez zvjezdice!) |
| saljem adrese u funkciju | `&a, &b` |
| struktura kroz pokazivac | `s->polje`, adresa polja: `&s->polje` |
| struktura direktno | `s.polje` |

---

*Ovim je kompletan krug pokazivaca i struktura — spreman si za
ispitne zadatke 1–15, gdje se ove tehnike koriste svaki dan.*
