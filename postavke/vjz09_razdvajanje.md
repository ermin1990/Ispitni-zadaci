# Zadatak 9 (vježbe) — Stabilno razdvajanje negativnih i nenegativnih vrijednosti

> Procijenjeno vrijeme rada: 60 minuta
> Koristi: pokazivači kroz nizove, `const` pokazivač, pomjeranje izlaznih
> pokazivača, vraćanje broja iz funkcije

## Priča

Mjerenja treba razdvojiti u **dvije grupe uz očuvanje izvornog redoslijeda**
unutar svake grupe. Funkcija prima adrese tri niza i vraća broj negativnih
elemenata. Glavni program iz tog rezultata izvodi broj nenegativnih i
prikazuje obje grupe bez sortiranja.

## Zahtjevi

- Za ulaz koristiti **`const int *`** pokazivač (samo čitanje)
- **Izlazne pokazivače pomjerati** nakon svakog upisa u odgovarajuću grupu
- **Nulu svrstati među nenegativne** vrijednosti
- Pomoćni nizovi imaju kapacitet 100; pri ispisu koristiti **stvaran broj**
  upisanih elemenata

## Ulazni podaci i pravila

- Unose se n (od 1 do 100) i cjelobrojne vrijednosti
- Oba izlazna niza imaju kapacitet 100
- **Zabranjeno sortiranje** — jer bi promijenilo redoslijed unutar grupe
- Funkcija **ne smije mijenjati izvorni niz**

## Kontrolni primjer

```
Ulaz:  6
       3 -1 0 -4 2 -2

Izlaz: Negativni:   -1 -4 -2
       Nenegativni: 3 0 2
```

## Raspad na korake

1. Unos: `n`, pa `n` vrijednosti u izvorni niz (`scanf` u petlji)
2. Funkcija `razdvoji(const int *izvor, int *negativni, int *nenegativni, int n)`
   — vraća broj negativnih:
   - dva pokazivača za upis: `int *pn = negativni;` i `int *pq = nenegativni;`
   - za svaki element izvora: negativan → `*pn++ = vrijednost;`,
     inače (0 je nenegativan!) → `*pq++ = vrijednost;`
   - povratak: `return pn - negativni;` (koliko je `pn` otišao naprijed!)
3. Broj nenegativnih = `n - brojNegativnih` (u glavnom programu)
4. Ispis obje grupe kroz petlje do stvarnog broja elemenata
