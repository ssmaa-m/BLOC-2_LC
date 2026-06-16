#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <strings.h>


void permute_tableau(int** tab1 , int** tab2){

    int* temp = *tab1;
    *tab1 = *tab2;
    *tab2 = temp;

}

int main () {

    int taille = 4;
    int* tab1 = malloc(taille * sizeof(int));
    int* tab2 = malloc(taille * sizeof(int));

    int t1[] = {1,6,5,8};
    int t2[] = {2,8,6,7};

    for(int i = 0; i < taille; i++){
        tab1[i] = t1[i];
        tab2[i] = t2[i];
    }

    printf("AVANT PERMUTATION\n");

    for(int i = 0; i < taille; i++){
        printf("%d " , tab1[i]);
    }

    printf("\n");

    for(int i = 0; i < taille; i++){
        printf("%d ", tab2[i]);
    }

    printf("\n");

    permute_tableau(&tab1,&tab2);

    printf("APRES PERMUTATION\n");

    for(int i = 0; i < taille; i++){
        printf("%d " , tab1[i]);
    }

    printf("\n");

    for(int i = 0; i < taille; i++){
        printf("%d " , tab2[i]);
    }


    free(tab1);
    free(tab2);
}