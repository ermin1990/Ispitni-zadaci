/* Z9 (vjezbe) - Stabilno razdvajanje negativnih i nenegativnih
 *
 * Unos niza, funkcija razdvoji pomjera izlazne pokazivace (pn++),
 * nula ide medju nenegativne, vraca broj negativnih.
 * Kontrola: 6 / 3 -1 0 -4 2 -2 -> Negativni: -1 -4 -2, Nenegativni: 3 0 2
 */

#include <stdio.h>
#include <stdlib.h>

void upisiIzvor(int *izvor, int brojUpisa)
{
    for (int i = 0; i < brojUpisa; i++)
    {
        printf("\nUpisite mjerenje %d: ", i + 1);
        scanf("%d", &izvor[i]);
    }
}

void izvorView(int *izvor, int brojUpisa)
{
    printf("\nVasa mjerenja su: ");
    for (int i = 0; i < brojUpisa; i++)
    {
        printf("%d ", izvor[i]);
    }
}

int razdvoji(int *negativni, int *neNegativni, int *citaj, int brojUpisa)
{
    int n = 0;
    for (int i = 0; i < brojUpisa; i++)
    {
        if (citaj[i] < 0)
        {
            *negativni++ = citaj[i];
            n++;
        }
        else
        {
            *neNegativni++ = citaj[i];
        }
    }
    return n;
}

int main()
{
    system("cls");

    int n;
    int izvor[100];

    int negativni[100];
    int neNegativni[100];

    int *citaj = izvor;

    printf("\nUpisite broj mjerenja koji zelite da unesete od 1 do 100 mjerenja.\nBroj mjerenja: ");
    scanf("%d", &n);

    upisiIzvor(izvor, n);
    izvorView(izvor, n);

    int brNegativnih = razdvoji(negativni, neNegativni, citaj, n);
    int brPozizivnih = n - brNegativnih;

    printf("\nNegativni brojevi: ");
    for (int i = 0; i < brNegativnih; i++)
    {
        printf("%d ", negativni[i]);
    }

    printf("\nNenegativni brojevi: ");
    for (int i = 0; i < brPozizivnih; i++)
    {
        printf("%d ", neNegativni[i]);
    }

    return 0;
}
