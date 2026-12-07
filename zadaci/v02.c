#include <stdio.h>
#include <stdlib.h>


void izmjenibrojeve(int *prvi,int *drugi){
/*
u zagradi tu pišemo *prvi-naziv prvog broja kako hoćemo, i za sve ostale tako za koje treba pointer.

također ispod treba da pišemo *prvi ili drugi ili bilo koji broj moramo ubaciti * kako bi to išlo a adresu i izmjenilo brojeve na datoj adresi.
*/
    int temp = *prvi;
    
    *prvi = *drugi;
    *drugi = temp;

}

int main(){
system("cls");

int a = 3;
int b = 7;


printf("\na=%d, b=%d",a,b);


izmjenibrojeve(&a,&b); 
/*prilikom slanja moramo kao i u deklaraciji napisati & ispred varijable da bi se poslala lokacija,
a u funkciji stavljamo *prvi da uzimamo vrijednost sa te adrese koju dobijemo.*/

printf("\na=%d, b=%d",a,b);

printf(" \n");
return 0;
}