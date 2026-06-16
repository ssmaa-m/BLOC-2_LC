#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main (int argc , char* argv[]) {

    int nb_mots = argc - 1;
    char** tab;

    tab = malloc(nb_mots * sizeof(char*));

    if(tab == NULL){
        exit(1);
    }

    for(int i = 0; i < nb_mots; i++){
        tab[i] = malloc((strlen(argv[i + 1]) + 1) * sizeof(char));

        if(tab[i] == NULL){
            exit(1);
        }
    }

    for(int i = 1; i < argc; i++){
        strcpy(tab[i - 1] , argv[i]);
    }

    // chaque mots
    for(int i = 0; i < nb_mots; i++){
        // chaque lettre du mots
        for(int j = 0; tab[i][j] != '\0' ; j++){
            tab[i][j] = toupper(tab[i][j]);
        }
    }

    for(int i = 0; i < nb_mots; i++){
        printf("%s ", tab[i]);
    }

    printf("\n");

    for(int i = 1; i < argc ; i++){
        printf("%s " , argv[i]);
    }

    printf("\n");

    for(int i = 0; i < nb_mots; i++){
        free(tab[i]);
    }
    free(tab);
}