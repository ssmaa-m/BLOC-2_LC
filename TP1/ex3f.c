#include <stdlib.h>
#include <stdio.h>
#include <limits.h>   // <-- pour INT_MAX

int main() {
    int n;

    printf("Entrez un nombre entier : ");
    scanf("%d", &n);

    int fact = 1;
    int index = 2;
    while(index <= n && fact <= INT_MAX / index) {
        fact = fact * index;
        index++;
    

    if(index <= n){
        printf("Error: integer overflow");
        exit(EXIT_FAILURE);
    }

    printf("%d! = %d\n", n, fact);
    exit(EXIT_SUCCESS);
}
