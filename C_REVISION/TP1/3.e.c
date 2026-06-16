#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main() {

    int n;
    printf("ENTREZ UN NOMBRE ENTIER :\n");
    scanf("%d" , &n);

    int index = 2;
    int fact = 1;

    while(index <= n){
        fact = fact * index;
        index++;
    }

    printf("La factorielle est : %d\n" , fact);
    printf("INT MAX = %d\n" , INT_MAX);

}
