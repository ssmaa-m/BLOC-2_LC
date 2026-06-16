#include <stdio.h>  // pour printf et scan
#include <stdlib.h> // pour malloc() et free()
#include <string.h> // pour strlen() et strcpy()
#include <ctype.h> // pour toupper() (convertir lettre en majuscule)

int main(int argc, char *argv[]){

    // 1 : tableau .
    char **tab = malloc((argc - 1) * sizeof(char *));

   // ! PAS OUBLIER
    if(tab == NULL){
        exit(1);
    }

    // 2 : boucle for + allocation de chaque ligne
    for(int i = 1; i < argc; i++){
        // longeur du mot !
        int taille = strlen(argv[i]);
        // taille + 1 car on oublie pas le /0
        // tab[i -1] car tab doit commencer a 0 et pas 1
        tab[i - 1] = malloc((taille + 1) * sizeof(char));

        if(tab[i - 1] == NULL){
            exit(1);
        }

        strcpy(tab[i - 1] , argv[i]);


        for(int j = 0; tab[i - 1][j] != '\0' ; j++){
            tab[i - 1][j] = toupper(tab[i - 1][j]);
        }

        // for(int j = 0; j < strlen(tab[i - 1]; j++)){
        // tab[i - 1][j] = toupper(tab[i-1][j]);
        //}
    }

    for(int i = 1; i < argc; i++){
        printf("%s ", argv[i]);
    }
    printf("\n");

    // on fait argc - 1 car on compte pas le titre
    for(int i = 0; i < argc - 1; i++){
        printf("%s ", tab[i]);
    }
    printf("\n");

    for(int i = 0; i < argc - 1; i++){
        free(tab[i]);
    }
    free(tab);
}