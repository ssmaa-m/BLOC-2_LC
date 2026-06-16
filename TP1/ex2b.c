#include <stdio.h>

// ON VEUT DES REELS ( double = lf)

int main (){
    double a, b; // on declare les 2 variable qui vont contenir les nombre qu'on tape au clavier
    printf("Entrez un premier nombre reel : ");
    scanf("%f", &a);
    printf("Entrez un second nombre au clavier");
    scanf("%f" , &b);
    printf("Le produit est %f\n", a*b);
}