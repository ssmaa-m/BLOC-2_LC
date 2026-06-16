#include <stdio.h>


// int = type de retour (la sa va renvoyer un int)
int main (){
    int a, b; // on declare les 2 variable qui vont contenir les nombre qu'on tape au clavier
    printf("Entrez un premier entier : ");
    scanf("%d", &a);
    printf("Entrez un second nombre au clavier");
    scanf("%d" , &b);
    printf("Le produit est %d\n", a*b);
}