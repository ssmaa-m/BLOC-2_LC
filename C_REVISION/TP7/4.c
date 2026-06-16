#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

char** copierArgs (char** tab, int n, int* ncp);
void trier (char** tab , int n);
void afficher (char ** tab , int n);

int main (int argc , char* argv[]) {
    int ncp;
    char** tab = copierArgs(argv, argc, &ncp);

    if(tab == NULL){
        exit(1);
    }

    printf("Arguments non triés :\n");
    afficher(tab , ncp);
    trier(tab , ncp);

    printf("Arguments triés :\n");
    afficher(tab , ncp);

    for(int i = 0; i < ncp; i++){
        free(tab[i]);
    }
    free(tab);
}


/**
 * PRE: tab: tableau de n chaînes de caractères
 * POST: *ncp: nombre de chaînes dans le tableau renvoyé
 * RES: renvoie un tableau contenant les chaînes de tab sans doublon
 *      (taille logique = taille physique); NULL si une erreur s'est produite
 */
char** copierArgs (char** tab, int n , int* ncp){

    char** tableau = malloc(n * sizeof(char*));

    if(tableau == NULL){
        return NULL;
    }

    bool present;
    int taille = 0;

    for(int i = 1; i < n; i++){ // on parcours tab

        present = false;

        for(int j = 0; j < taille; j++){ // on parcours tableau
            if(strcmp(tableau[j] , tab[i]) == 0) {
                present = true;
                break;
            }
        }

        if(!present) {
            int taille_chaine = strlen(tab[i]) + 1;
            tableau[taille] = malloc(taille_chaine * sizeof(char));
            strcpy(tableau[taille],tab[i]);
            taille++;
        }
    }

    *ncp = taille;
    return tableau;
}

/**
 * PRE: tab: tableau de n chaînes de caractères
 * POST: les n chaînes de tab sont triées par ordre alphabétique
 *       (algorithme: tri par sélection)
 */
void trier(char** tab, int n){

    for(int i = 0 ; i < n - 1; i++){

        int min = i;

        for(int j = i + 1; j < n; j++){
            if(strcmp(tab[j] ,tab[min]) < 0){
                min = j;
            }
            
        }

        if(min != i){
           char* temp = tab[i];
           tab[i] = tab[min];
           tab[min] = temp;
        }
    }
}

/**
 * PRE: tab: tableau de n chaînes de caractères
 * POST: affiche les chaînes de tab (à raison d'une par ligne,
 *       précédée par leur numéro)
 */
void afficher(char** tab, int n){
    for(int i = 0; i < n; i++){
        printf("%d - %s\n" , (i + 1) , tab[i]);
    }
}