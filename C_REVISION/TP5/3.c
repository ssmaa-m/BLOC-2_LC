#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <strings.h>
#include <ctype.h>
#include <string.h>

#define TAILLE_MAX 256
#define Identifiant 5

int main () {

    int taille_logique = 0;
    int taille_physique = 5;

    char** coffres = malloc(taille_physique * sizeof(char*));

    if(coffres == NULL){
        exit(1);
    }

    char ligne[TAILLE_MAX];
    bool present = false;
    while(fgets(ligne , TAILLE_MAX , stdin) != NULL){

        ligne[strlen(ligne) - 1] = '\0';

        int index = -1;
        present = false;

        for(int i = 0; i < taille_logique; i++){
            if(strncmp(coffres[i] , ligne , Identifiant) == 0){
                present = true;
                index = i;
                break;
            }
        }

        if(present){
            int nouvelle_taille = strlen(coffres[index]) + strlen(ligne + Identifiant) + 1;
            coffres[index] = realloc(coffres[index] , nouvelle_taille * sizeof(char*));
            strcat(coffres[index] , ligne + Identifiant);
        }else{

            if(taille_logique == taille_physique){
                taille_physique = taille_physique * 2;
                coffres = realloc(coffres , taille_physique * sizeof(char*));

                if(coffres == NULL){
                    exit(1);
                }
            }
            
            int taille_ligne = strlen(ligne) + 1; 
            coffres[taille_logique] = malloc(taille_ligne * sizeof(char));
            strcpy(coffres[taille_logique] , ligne);
            taille_logique++;
        }

    }

    for(int i = 0; i < taille_logique; i++){
        printf("%s\n" , coffres[i]);
    }


}