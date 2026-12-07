/* v10 - Funkcija vraca ADRESU: koji je bolji student?
 *
 * bolji() prima dvije adrese, usporedjuje prosjeke kroz strijelu
 * i vraca adresu pobjednika; 0 (NULL) kad su jednaki.
 * U mainu provjera ide na ADRESU (p != 0), bez zvjezdice.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student
{
    char ime[20];
    int godine;
    double prosjek;
};

void ispisiStudenta(struct student s)
{
    printf("\n%s, %d. godina, prosjek %.2lf", s.ime, s.godine, s.prosjek);
}

void upisiStudenta(struct student *s)
{
    printf("\nMolim vas unesite ime studenta: ");
    scanf(" %19[^\n]", s->ime);

    printf("\nMolim vas unesite godinu studenta: ");
    scanf("%d", &s->godine);

    printf("\nMolim vas unesite prosjek studenta: ");
    scanf("%lf", &s->prosjek);
}

struct student *boljistudent(struct student *s1, struct student *s2)
{
    if (s1->prosjek > s2->prosjek)
    {
        return s1;
    }
    else if (s2->prosjek > s1->prosjek)
    {
        return s2;
    }
    else
    {
        return 0; /* nema pobjednika: adresar "nema rezultata" */
    }
}

int main()
{
    system("cls");

    struct student s1;
    struct student s2;

    upisiStudenta(&s1);
    upisiStudenta(&s2);

    struct student *p = boljistudent(&s1, &s2);

    if (p != 0)
    {
        printf("\nBolji student je: \n%s sa prosjekom od %.2lf", p->ime, p->prosjek);
    }
    else
    {
        printf("\nStudenti imaju isti prosjek.");
    }

    return 0;
}
