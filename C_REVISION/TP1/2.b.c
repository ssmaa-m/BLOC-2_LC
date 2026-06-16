#include <stdio.h>
#include <stdlib.h>

int main() {

    float a;
    float b;

    printf("----------PRODUIT DE DEUX REELS------------\n");
    printf("Entrez un premier reel : \n");
    scanf("%f" , &a);

    printf("\n");
    
    printf("Entrez un deuxiemme reel : \n");
    scanf("%f", &b);

    float produit = a * b;
    printf("---REPONSE---\n");
    printf("%f * %f = %f\n" , a , b , produit);
}