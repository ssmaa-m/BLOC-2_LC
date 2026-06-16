#include <stdio.h>

int main() {
    int n;

    printf("Entrez un entier strictement positif : ");
    scanf("%d" , &n);

    if(n <= 0){
        printf("Erreur : vous n'avez pas introduit un nombre positif");
        return 1;
    }

    printf("Les diviseur de %d sont :\n" , n);

    for(int i = 1 ; i <= n; i++){
        if(n % i == 0){
            printf("%d\n", i);
        }
    }

    return 0;
}