#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <strings.h>
#include <string.h>

// INTERDIT DE PERMUTE VALEUR PAR VALEUR (PAS DE STRCPY)

void permute_chaine(char** ligne1 , char** ligne2){

    char* temp = *ligne1;
    *ligne1 = *ligne2;
    *ligne2 = temp;

}

int main () {

    char* ligne1 = "je t'aime";
    printf("Contenue ligne 1 : %s\n" , ligne1);
    char* ligne2 = "asma la plus belle";
    printf("Contenue ligne 2 : %s\n" , ligne2);

    permute_chaine(&ligne1,&ligne2);

    printf("Contenue ligne 1 apres premutation : %s\n" , ligne1);
    printf("Contenue ligne 2 apres permutation : %s\n" , ligne2);
    
}