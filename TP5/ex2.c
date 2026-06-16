#include <stdio.h> // pour printf et scan
#include <stdlib.h> // pour malloc et realloc
#include <string.h> // pour strcopy etc
#include <ctype.h> // pour toupper

#define TAILLE 29

int main(int argc , char *argv[]){

      int nb_fois_pas_present = 0;

    for(int i = 1; i < argc; i++){
        printf("%d: %s\n", i , argv[i]);
    }

    char mot[TAILLE];
    while(fgets(mot, TAILLE, stdin) != NULL){

        // indice de fin de mot
        if(mot[strlen(mot) - 1] != '\n'){
            printf("Mot trop long , veuiller entre un mot de max 27 caracteres.\n");

            // vide le buffer !! 
            int c;
            while((c = getchar()) != '\n' && c != EOF){}
            // sa veut dire recommencer le while 
            continue;

        }

        // enleve le n et le remplace par \0
        mot[strcspn(mot, "\n")] = '\0';

        // 1
        printf("Mot lu : %s\n" , mot);
        printf("Longeur du mot : %ld\n", strlen(mot));

        // 2 
        int present = 0;

        for(int i = 1; i < argc; i++){
            if(strcmp(argv[i], mot) == 0){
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