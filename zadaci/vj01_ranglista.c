/* Vj Z1 (vjezbe) - Rang-lista studenata
 *
 * Niz struktura, unos kroz pokazivac (&grupa[i]), zamjena CIJELE strukture
 * (temp tipa struct), bubble sort opadajuce po ukupno (uslov <).
 * Kontrola: 2 / Boris Bosic 15 20 30 / Ana Ilic 20 25 40
 * -> sortirano: Ana Ilic 85, Boris Bosic 65
 */

#include <stdio.h>
#include <stdlib.h>

struct Student
{
    char ime[21];
    char prezime[21];

    int a1;
    int a2;
    int a3;

    int ukupno;
};

void unesiStudenta(struct Student *s)
{
    printf("\nUnesi ime: ");
    scanf("%s", s->ime);

    printf("\nUnesi prezime: ");
    scanf("%s", s->prezime);

    printf("\nUnesi bodove za a1 (0-20): ");
    scanf("%d", &s->a1);

    printf("\nUnesi bodove za a2 (0-30): ");
    scanf("%d", &s->a2);

    printf("\nUnesi bodove za a3 (0-50): ");
    scanf("%d", &s->a3);

    s->ukupno = s->a1 + s->a2 + s->a3;
}

void studentiView(struct Student *s, int brojStudenata)
{
    for (int i = 0; i < brojStudenata; i++)
    {
        printf("\n%s %s %d %d %d (=%d) ", s[i].ime, s[i].prezime, s[i].a1, s[i].a2, s[i].a3, s[i].ukupno);
    }
}

void zamijeni(struct Student *sj, struct Student *sjj)
{
    struct Student temp = *sj;
    *sj = *sjj;
    *sjj = temp;
}

void sortirajStudente(struct Student *s, int brStudenata)
{
    for (int i = 0; i < brStudenata - 1; i++)
    {
        for (int j = 0; j < brStudenata - 1 - i; j++)
        {
            if (s[j].ukupno < s[j + 1].ukupno)
            {
                zamijeni(&s[j], &s[j + 1]);
            }
        }
    }
}

int main()
{
    system("cls");

    int n;

    struct Student grupa[50];

    printf("\nUnesite broj studenata za upis: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        printf("\nStudent %d:\n", i + 1);
        unesiStudenta(&grupa[i]);
    }

    studentiView(grupa, n);
    sortirajStudente(grupa, n);
    studentiView(grupa, n);

    return 0;
}
