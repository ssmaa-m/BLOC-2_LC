#include <stdio.h>
#include <limits.h>   // <-- pour INT_MAX

int main() {
    int n;

    printf("Entrez un nombre entier : ");
    scanf("%d", &n);

    if (n < 0) {
        printf("Erreur : entrez un nombre positif ou égal à 0\n");
        return 1;
    }

    int fact = 1;

    for (int i = 1; i <= n; i++) {
        fact = fact * i;
    }

    printf("%d! = %d\n", n, fact);
    printf("INT_MAX = %d\n", INT_MAX);  // <-- affichage de la limite d’un int

    return 0;
}
