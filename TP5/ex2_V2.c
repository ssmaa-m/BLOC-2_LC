#include <stdio.h> // pour printf et scan
#include <stdlib.h> // pour malloc et realloc
#include <string.h> // pour strcopy etc
#include <ctype.h> // pour toupper
#include <strings.h> // pour strcasecmp

#define TAILLE 29

int main(int argc , char *argv[]){

    int nb_fois_pas_present = 0;

    for(int i = 1; i < argc; i++){
        printf("%d: %s\n", i , argv[i]);
    }

    char mot[TAILLE];
    while(fgets(mot, TAILLE, stdin) != NULL){


        if(mot[strlen(mot) - 1] != '\n'){
            printf("Mot trop long , veuiller entre un mot de max 27 caracteres.\n");

            int c;
            while((c = getchar()) != '\n' && c != EOF){}
            continue;

        }

        mot[strcspn(mot, "\n")] = '\0';

        
        printf("Mot lu : %s\n" , mot);
        printf("Longeur du mot : %ld\n", strlen(mot));

       
        int present = 0;

        for(int i = 1; i < argc; i++){
            // compare sans calcule la case
            if(strcasecmp(argv[i], mot) == 0){
                present = 1;
                break;
            }
        }

        if(present == 1){
            printf("Mot present\n");
        }else{
            printf("Mot absent\n");
            nb_fois_pas_present++;
        }
    
    }

    printf("Nombre fois qu'un mot lu n'a pas ete trouve dans argv : %d\n" , nb_fois_pas_present);

}