#include <stdlib.h>
#include <stdio.h>
#include <limits.h>   // <-- pour INT_MAX

int main() {
    int n;

    printf("Entrez un nombre entier : ");
    scanf("%d", &n);

    int fact = 1;

    for (int i = 2; i <= n; i++) {
        // voir ex chat gpt
        if(fact > INT_MAX / i){
            printf("Erreur");
            exit(EXIT_FAILURE);
        }
        fact = fact * i;
    }

    printf("%d! = %d\n", n, fact);
    exit(EXIT_SUCCESS);
}
