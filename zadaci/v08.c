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

void upisiGodinu(struct student *s, int nova){
    s->godine = nova;
}

int main()
{
    system("cls");

    struct student s2;


    printf("\nMolimo vas unesite ime studenta:");
    scanf(" %19[^\n]", s2.ime);

    printf("\nMolimo vas unesite godinu studenta:");
    scanf("%d", &s2.godine);

    printf("\nMolimo vas unesite prosjek studenta:");
    scanf("%lf", &s2.prosjek);


    ispisiStudenta(s2);

    upisiGodinu(&s2,2);

    ispisiStudenta(s2);

    return 0;
}