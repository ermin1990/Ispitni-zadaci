/* Z2 - Materijal za pod radionice
 *
 * Vjezba:
 *   - long long za proizvode (povrsine)
 *   - zaokruzivanje navise cjelobrojno: (x + y - 1) / y
 *   - izbjegavanje cjelobrojnog dijeljenja pri pretvorbi cm2 -> m2
 *
 * Kontrolni primjer:
 *   400 x 300 cm, plocica 30 cm, kutija 10 kom, 20 KM
 *   -> 134 bez rezerve, 11 rezervnih, 145 potrebno
 *   -> 15 kutija = 150 plocica, visak 5
 *   -> ljepilo 3 kg/m2 po 2 KM/kg, ukupno 372.00 KM
 */

#include <stdio.h>

#define REZERVA_POSTO 8

int main(void) {
    int duzina, sirina;        /* prostorija u cm, 1..5000 */
    int stranica;              /* plocica u cm, kvadratna */
    int uKutiji;               /* plocica po kutiji, 1..50 */
    double cijenaKutije;
    double potrosnjaLjepila;   /* kg po m2 */
    double cijenaLjepilaKg;

    printf("Duzina prostorije (cm): ");
    scanf("%d", &duzina);

    printf("Sirina prostorije (cm): ");
    scanf("%d", &sirina);

    printf("Stranica plocice (cm): ");
    scanf("%d", &stranica);

    printf("Broj plocica u kutiji: ");
    scanf("%d", &uKutiji);

    printf("Cijena kutije (KM): ");
    scanf("%lf", &cijenaKutije);

    printf("Potrosnja ljepila (kg/m2): ");
    scanf("%lf", &potrosnjaLjepila);

    printf("Cijena kilograma ljepila (KM): ");
    scanf("%lf", &cijenaLjepilaKg);

    /* st. 1: povrsine u kvadratnim centimetrima */
    long long povrsinaPoda    = (long long)duzina * sirina;
    long long povrsinaPlocice = (long long)stranica * stranica;
    double    povrsinaPodaM2  = povrsinaPoda / 10000.0; /* bez gubitka razlomka */

    /* st. 2: zaokruzivanje navise cjelobrojnim dijeljenjem */
    long long bezRezerve = (povrsinaPoda + povrsinaPlocice - 1) / povrsinaPlocice;

    /* st. 3: rezerva 8 posto, takodjer navise */
    long long rezervni = (bezRezerve * REZERVA_POSTO + 99) / 100;
    long long potrebno = bezRezerve + rezervni;

    printf("\nPovrsina poda: %lld cm2 = %.4f m2\n", povrsinaPoda, povrsinaPodaM2);
    printf("Povrsina plocice: %lld cm2\n", povrsinaPlocice);
    printf("Plocica bez rezerve: %lld\n", bezRezerve);
    printf("Rezervnih plocica: %lld\n", rezervni);
    printf("Ukupno potrebno: %lld\n", potrebno);

    /* st. 4: kupovina cijelih kutija */
    long long kutije   = (potrebno + uKutiji - 1) / uKutiji;
    long long kupljeno = kutije * uKutiji;
    long long visak    = kupljeno - potrebno;
    double cijenaSvihKutija = kutije * cijenaKutije;

    printf("Kupujemo: %lld kutija = %lld plocica, visak: %lld\n",
           kutije, kupljeno, visak);
    printf("Cijena kutija: %.2f KM\n", cijenaSvihKutija);

    /* st. 5: ljepilo se kupuje na tacnu masu, bez pakovanja */
    double masaLjepila    = povrsinaPodaM2 * potrosnjaLjepila;
    double cijenaLjepila  = masaLjepila * cijenaLjepilaKg;
    double ukupnaNabavka  = cijenaSvihKutija + cijenaLjepila;

    printf("Ljepilo: %.2f kg = %.2f KM\n", masaLjepila, cijenaLjepila);
    printf("Ukupna nabavka: %.2f KM\n", ukupnaNabavka);

    return 0;
}
