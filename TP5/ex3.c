#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define TAILLE_ID 5
#define TAILLE 256

int main(){

    // taille physique
    int capacite_physique = 5;

    // taille logique 
    int nb_coffre_logique = 0;

    char **coffre  = malloc(capacite_physique * sizeof(char *));

    if(coffre == NULL){
        exit(1);
    }

    // on lit chaque ligne avec fgets
    char ligne[TAILLE];
    while(fgets(ligne , TAILLE , stdin)){

        ligne[strcspn(ligne , "\n") ] = '\0';
    
        // on regarde si le coffre contient la ligne
        bool contains = false;
        int index = 0;
        while(index < nb_coffre_logique && !contains){
            if(strncmp(ligne,coffre[index], TAILLE_ID) == 0) {
                contains = true;
            }else{
                index++;
            }
        }
        
        // SI LA TABLE CONTIENT PAS LE COFFRE 
        if(!contains){
            // cas de table pleine
            if(capacite_physique == nb_coffre_logique){
                capacite_physique = capacite_physique * 2; // on double la taille

                coffre = realloc(coffre , capacite_physique *sizeof(char*));

                if(coffre == NULL){
                    exit(1);
                }
            }
            coffre[nb_coffre_logique] = malloc(strlen(ligne) + 1);
            strcpy(coffre[nb_coffre_logique] , ligne);
            nb_coffre_logique++;

        }else{ // SI LA TABLE CONTIENT DEJA LE COFFRE

            // concaténation ( ligne + 5 pour commencer apres l'identifiant c'est pas la longeur mais l'adresse !!!) et +1 pour le /0
            size_t tailleLigne = strlen(coffre[index]) + strlen(ligne + TAILLE_ID) + 1;
            // coffre[index] = chaine de caractere donc char seul pas char*
            coffre[index] = realloc(coffre[index] , tailleLigne);

            if(coffre[index] == NULL){
                exit(1);
            }

            strcat(coffre[index] , ligne + TAILLE_ID); // ARITHMETIQUE DES POINTEURS
        }
    }

    // AFFICHAGE DES COFFRE
    printf("\nCOFFRES-FORTS:\n");
    for(int i = 0; i < nb_coffre_logique; i++){
        printf("%s\n" , coffre[i]);
    }

    // LIBERATION DE LA MEMOIRE
    for(int i = 0; i < nb_coffre_logique; i++){
        free(coffre[i]);
    }
    free(coffre);
}