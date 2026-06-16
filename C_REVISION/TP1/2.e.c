#include <stdio.h>
#include <stdlib.h>

int main() {
    
    int a;
    int b;

    while(1) {
      printf("ENTREZ UN ENTIER (n > 0) :\n");
      scanf("%d" , &a);
      printf("ENTREZ UN DEUXIEMME ENTIER ( n > 0) : \n");
      scanf("%d" , &b);

      if(a == 0 || b == 0){
        printf("ERREUR LA DIVISION PAR 0 EST INTERDITE , VEUILLEZ RECOMMENCER\n");
        continue;
      }

      break;
    }   

    int dividende;
    int diviseur; 

    if(a < b){
        diviseur = a;
        dividende = b;
    }else{
        diviseur = b;
        dividende = a;
    }

    int reste = dividende;
    int quotient = 0;

    while(reste >= diviseur){
        reste = reste - diviseur;
        quotient = quotient + 1;
    }

    printf("Reste = %d\n" , reste);
    printf("Quotient = %d\n" , quotient);
}