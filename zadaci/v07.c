#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student
{
    char ime[20];
    int godine;
    double prosjek;
};

void ispisiStudenta(struct student s){

    printf("\n%s, %d. godina, prosjek %.2lf",s.ime,s.godine,s.prosjek);

}

int main()
{
    system("cls");

    struct student s1;
    struct student s2;

    strcpy(s1.ime, "Amina");
    s1.godine = 2;
    s1.prosjek = 8.6;

    printf("\nMolimo vas unesite ime studenta:");
    scanf(" %19[^\n]", s2.ime);

    printf("\nMolimo vas unesite godinu studenta:");
    scanf("%d", &s2.godine);

    printf("\nMolimo vas unesite prosjek studenta:");
    scanf("%lf", &s2.prosjek);


    ispisiStudenta(s1);
    ispisiStudenta(s2);


    return 0;
}