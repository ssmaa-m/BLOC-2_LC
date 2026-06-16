#include <stdio.h>

int main() {
    int n;

    printf("Entrez un nombre entier : ");
    scanf("%d", &n);

    if (n < 0) {
        printf("Erreur : entrez un nombre positif ou égal à 0\n");
        return 1; // sortie avec erreur
    }

    int fact = 1;

    for (int i = 1; i <= n; i++) {
        fact = fact * i;
    }

    printf("%d! = %d\n", n, fact);

    return 0; // sortie normale
}
