#include <stdio.h>
#include <stdlib.h>

#define Procenat 10

void povecaj(double *cijena, double procenat)
{

    *cijena = (*cijena) + (*cijena) * procenat / 100.00;
}

int main()
{

    system("cls");

    double cijena = 100.00;

    printf("\nCijena prije procenta: %.2f", cijena);
    povecaj(&cijena, Procenat);
    printf("\nCijena nakon procenta: %.2f", cijena);

    return 0;
}