#include <stdio.h>
#include <stdlib.h>
#include <limits.h> // INT_MAX

int main() {

    while(1){

    int n;
    printf("ENTREZ UN NOMBRE ENTIER :\n");
    scanf("%d" , &n);

    int fact = 1;

    for(int i = 2; i <= n; i++){
        
        if(fact > INT_MAX / i){
            printf("ERREUR : le calcul de la factorielle depasse les capacités du type int.\n");
            break;
        }
        
        fact = fact * i;
    }

       printf("La factorielle est : %d\n" , fact);
       printf("INT MAX = %d\n" , INT_MAX);

    }
  
}
