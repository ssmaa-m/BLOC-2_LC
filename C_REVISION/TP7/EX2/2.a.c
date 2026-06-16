#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>


/**
* PRE : 
* POST :
* RES : 
*/
void fct_permute(int* entier1 , int* entier2){

    int n = *entier1;
    int x = *entier2;

    int temp = n;
    n = x;
    x = temp;

    *entier1 = n;
    *entier2 = x;
}


int main () {

    int a;
    int b;
    printf("Entrez un premier entier :\n");
    scanf("%d", &a);
    printf("Entrez un deuxiemme entier :\n");
    scanf("%d" , &b);

    fct_permute(&a,&b);

    printf("APRES PERMUTATION :\n");
    printf("Valeurs du premier entier : %d\n" , a);
    printf("Valeurs du deuxiemme entier : %d\n" , b);
}