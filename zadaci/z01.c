#include <stdio.h>
#include <stdlib.h>

struct putovanje
{
    int brojUcesnika;
    double udaljenost;
    double potrosnja;
    double gorivo;
    double obrok;
    double ulaznice;
};

void upisi(struct putovanje *p)
{
    printf("\nMolimo vas unesite slijedeće podatke u nastavku: ");

    printf("\nBroj učesnika na putovanju: ");
    scanf("%d", &p->brojUcesnika);

    printf("\nUdaljenost u km: ");
    scanf("%lf", &p->udaljenost);

    printf("\nPotrosnju goriva: ");
    scanf("%lf", &p->potrosnja);

    printf("\nGorivo: ");
    scanf("%lf", &p->gorivo);

    printf("\nCijenu obroka: ");
    scanf("%lf", &p->obrok);

    printf("\nCijenu ulaznice: ");
    scanf("%lf", &p->ulaznice);
}


int main()
{
    system("cls");

    

    struct putovanje p;
    upisi(&p);

    double ukupnaUdaljenost = p.udaljenost * 2;

    double litre = (ukupnaUdaljenost * p.potrosnja) / 100;

    double trosakGoriva = litre * p.gorivo;

    double trosakObroka = p.brojUcesnika * p.obrok;

    double trosakUlaznica = p.brojUcesnika * p.ulaznice;

    double budzet = trosakGoriva + trosakObroka + trosakUlaznica;

    double rezerva = budzet*10/100;

    double udioGoriva = trosakGoriva/budzet*100;


    double sRezervom = budzet + rezerva;
    double poOsobi = sRezervom/p.brojUcesnika;


    printf("\nGorivo (%.1f l):\t%.2f KM",litre, trosakGoriva);
    printf("\nObroci:\t\t%.2f KM",trosakObroka);
    printf("\nUlaznice:\t%.2f KM",trosakUlaznica);
    printf("\nUkupno:\t\t%.2f KM",budzet);

    printf("\nS rezervom:\t%.2f KM",sRezervom);
    printf("\nPo ucesniku:\t%.2f KM",poOsobi);
    printf("\nUdio goriva: %.2f%%",udioGoriva);



    

    return 0;
}