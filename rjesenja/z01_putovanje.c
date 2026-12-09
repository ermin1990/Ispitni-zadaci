/* Z1 - Planiranje studentskog putovanja
 *
 * Vjezba:
 *   - struktura koja grupise povezane podatke
 *   - unos kroz pokazivac na strukturu (& + *)
 *   - double aritmetika: %lf pri unosu, %.2f pri ispisu
 *   - pregledan izvjestaj sa \n i \t
 *
 * Kontrolni primjer:
 *   10 ucesnika, 100 km, 8 l/100km, gorivo 2.50, obrok 12, ulaznica 8
 *   -> ukupno 240.00, s rezervom 264.00, po osobi 26.40, gorivo 16.67%
 */

#include <stdio.h>

#define REZERVA 0.10 /* 10 posto rezerve */

struct putovanje {
    int    ucesnici;      /* 1..60 */
    int    udaljenostKm;  /* 1..500, jedan smjer */
    double potrosnja;     /* litara na 100 km (sva vozila zajedno) */
    double cijenaGoriva;  /* KM po litru */
    double cijenaObroka;  /* KM po osobi */
    double cijenaUlaznice;/* KM po osobi */
};

struct troskovi {
    double ukupnaUdaljenost; /* odlazak + povratak, km */
    double litreGoriva;
    double trosakGoriva;
    double trosakObroka;
    double trosakUlaznica;
    double ukupno;           /* bez rezerve */
};

/* funkcija upisuje u strukturu -> mora dobiti adresu */
void unesiPodatke(struct putovanje *p) {
    printf("Broj ucesnika: ");
    scanf("%d", &p->ucesnici);

    printf("Udaljenost u jednom smjeru (km): ");
    scanf("%d", &p->udaljenostKm);

    printf("Potrosnja vozila (l/100 km): ");
    scanf("%lf", &p->potrosnja);

    printf("Cijena litra goriva (KM): ");
    scanf("%lf", &p->cijenaGoriva);

    printf("Cijena obroka (KM): ");
    scanf("%lf", &p->cijenaObroka);

    printf("Cijena ulaznice (KM): ");
    scanf("%lf", &p->cijenaUlaznice);
}

/* sva racunanja na jednom mjestu, bez zaokruzivanja medjurezultata */
void izracunajTroskove(const struct putovanje *p, struct troskovi *t) {
    t->ukupnaUdaljenost = 2.0 * p->udaljenostKm;
    t->litreGoriva      = t->ukupnaUdaljenost * p->potrosnja / 100.0;
    t->trosakGoriva     = t->litreGoriva * p->cijenaGoriva;
    t->trosakObroka     = (double)p->ucesnici * p->cijenaObroka;
    t->trosakUlaznica   = (double)p->ucesnici * p->cijenaUlaznice;
    t->ukupno           = t->trosakGoriva + t->trosakObroka + t->trosakUlaznica;
}

int main(void) {
    struct putovanje put;
    struct troskovi  t;

    unesiPodatke(&put);

    printf("\nUneseni podaci:\n");
    printf("\tUcesnika:        %d osoba\n", put.ucesnici);
    printf("\tUdaljenost:      %d km (jedan smjer)\n", put.udaljenostKm);
    printf("\tPotrosnja:       %.1f l/100 km\n", put.potrosnja);
    printf("\tGorivo:          %.2f KM/l\n", put.cijenaGoriva);
    printf("\tObrok:           %.2f KM/osobi\n", put.cijenaObroka);
    printf("\tUlaznica:        %.2f KM/osobi\n", put.cijenaUlaznice);

    izracunajTroskove(&put, &t);

    /* st. 3: zajednicki budzet */
    printf("\nStavke budzeta:\n");
    printf("\tGorivo (%.0f km, %.2f l):   %8.2f KM\n",
           t.ukupnaUdaljenost, t.litreGoriva, t.trosakGoriva);
    printf("\tObroci:                    %8.2f KM\n", t.trosakObroka);
    printf("\tUlaznice:                  %8.2f KM\n", t.trosakUlaznica);
    printf("\tUkupno bez rezerve:        %8.2f KM\n", t.ukupno);

    /* st. 4: rezerva i iznos po ucesniku */
    double rezerva  = t.ukupno * REZERVA;
    double sRezervom = t.ukupno + rezerva;
    double poOsobi  = sRezervom / put.ucesnici;

    printf("\nRezerva 10%%:               %8.2f KM\n", rezerva);
    printf("Ukupno s rezervom:         %8.2f KM\n", sRezervom);
    printf("Po ucesniku:               %8.2f KM\n", poOsobi);

    /* st. 5: uredjen zavrsni ispis - udio goriva u osnovnom budzetu */
    double udioGoriva = t.trosakGoriva / t.ukupno * 100.0;

    printf("\n=============== IZVJESTAJ ===============\n");
    printf("Studentsko putovanje - %d ucesnika\n", put.ucesnici);
    printf("\n");
    printf("Prijevoz:\t%.2f KM\n", t.trosakGoriva);
    printf("Obroci:\t\t%.2f KM\n", t.trosakObroka);
    printf("Ulaznice:\t%.2f KM\n", t.trosakUlaznica);
    printf("\t\t--------\n");
    printf("Ukupno:\t\t%.2f KM\n", t.ukupno);
    printf("S rezervom:\t%.2f KM\n", sRezervom);
    printf("Po ucesniku:\t%.2f KM\n", poOsobi);
    printf("\n");
    printf("Udio goriva u osnovnom budzetu: %.2f%%\n", udioGoriva);

    return 0;
}
