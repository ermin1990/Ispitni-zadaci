#include <stdio.h>
#include <stdlib.h>

int main(){

system("cls");

int x = 5;

int *p = &x;

printf("x = %d\n",x);
printf("*p = %d\n", *p);

printf("adresa: %p\n",(void*)&x);

printf("adresa preko &x: %p\n", (void*)&x);
printf("adresa preko p:  %p\n", (void*)p); 

*p = 10;

printf("x je sada: %d\n", x);


printf("\n");
return 0;
}