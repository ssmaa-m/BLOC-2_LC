#include <stdlib.h>
#include <stdio.h>
#include <limits.h>   // <-- pour INT_MAX

int main() {
    int n;

    printf("Entrez un nombre entier : ");
    scanf("%d", &n);

    int fact = 1;
    int index = 2;
    while(index <= n) {
        if(fact > INT_MAX / index){
         printf("Error: integer overflow");
         exit(EXIT_FAILURE);
        }
        fact = fact * index;
        index++;
    }

    printf("%d! = %d\n", n, fact);
    exit(EXIT_SUCCESS);
}
