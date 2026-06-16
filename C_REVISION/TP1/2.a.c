#include <stdio.h>
#include <stdlib.h>

int main() {

    int a;
    int b;

    printf("----------PRODUIT DE DEUX ENTIERS------------\n");
    printf("Entrez un premier entier : \n");
    scanf("%d" , &a);

    printf("\n");
    
    printf("Entrez un deuxiemme entier : \n");
    scanf("%d", &b);

    int produit = a * b;
    printf("---REPONSE---\n");
    printf("%d * %d = %d\n" , a , b , produit);
}