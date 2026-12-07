#include <stdio.h>
#include <stdlib.h>

void razdijeli(int broj, int djelilac, int *koliko, int *ostatak)
{

    *koliko = (broj) / (djelilac);
    *ostatak = (broj) % (djelilac);
}

int main()
{

    system("cls");

    int broj = 17;
    int djelilac = 5;

    int koliko = 0;
    int ostatak = 0;

    printf("\nKoliko=%d | Ostatak=%d", koliko, ostatak);

    razdijeli(broj, djelilac, &koliko, &ostatak);

    printf("\nKoliko=%d | Ostatak=%d", koliko, ostatak);

    return 0;
}