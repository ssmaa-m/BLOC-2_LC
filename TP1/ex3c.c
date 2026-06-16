#include <stdio.h>
#include <limits.h>

int main () {
    int n;

    printf("Entrez un nombre entier positif: ");
    scanf("%d", &n);

    float fact = 1;
    for (int i=2; i<=n; i++) {
        fact = fact * i;
    }

    printf("%d! = %.0f\n", n, fact);
}