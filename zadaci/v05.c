#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student{
    char ime[20];
    int godine;
    double prosjek;
};

int main()
{
    system("cls");


    struct student Student;

    strcpy(Student.ime,"Amina");
    Student.godine = 2;
    Student.prosjek = 8.75;

    printf("%s, %d. godina, prosjek %.2f\n",Student.ime, Student.godine, Student.prosjek);

    


    return 0;
}