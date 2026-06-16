#include <stdio.h>
#include <stdlib.h>

int main() {

    while(1){

    int n;
    printf("ENTREZ UN NOMBRE ENTIER :\n");
    scanf("%d" , &n);

    double fact = 1;

    for(int i = 2; i <= n; i++){
        fact = fact * i;
    }

    printf("La factorielle est : %.0f\n" , fact);
    }
  
}
