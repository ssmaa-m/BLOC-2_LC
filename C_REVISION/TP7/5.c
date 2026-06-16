#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

/*
* 
* POST : La fonction recupere la legende , le tableau et la taille logique du tableau
*        va ensuite affiché la legende puis le contenue du tableau
* RES  : Renvoie la table de int accompagné d'une legende
*/
void imprimerTable (char *legende , int *tab , int sz) {
    printf("%s\n" , legende);

    for(int i = 0; i < sz; i++){
        printf("%d" , tab[i]);
        printf("\n");
    }
}



// POUR AJOUTER VALEUR :

/*
J'aurais pu faire une version plus simple avec des variables temporaire 
pour nous evité de devoir mettre a chaque fois * et d'utilise l'arithmetique des pointeurs
pour sa tu dois pour chaque attribut donnée dans la signature de la fonction cree une variable temporaire

int *tableau = *tab;
int  tailleLogique  = *tailleL
int  taillePhysique = *tailleP

ensuite dans tous le code tu n'utilise plus de * 

et a la fin avant de return true ! tu dois assigné les valeurs dans les parametres
*tab            = tableau;
*tailleL        = tailleLogique;
*taillePhysique = tailleP;
*/

/*
* PRE  : valeur doit etre non null et un int
* POST : la fonction s'occupe de recpere la valeur demande et l'ajoute dans la table , elle augmente sa taille logique 
*        et sa taille physique si tailleL == tailleP
* RES  : Return true en cas de reussite , false en cas d'echec.
*/
bool ajouterTable (int **tab , int *tailleL , int *tailleP , int valeur) {
    if(*tab == NULL){
        *tailleL = 0;
        *tailleP = 3;

        *tab = malloc((*tailleP) * sizeof(int));

        if(*tab == NULL){
            return false;
        }
    }

    if(*tailleL == *tailleP){
        *tailleP = *tailleP * 2;
        int *tmp = realloc(*tab, (*tailleP) * sizeof(int));

        if(tmp == NULL){ 
            return false;
        }
        *tab = tmp;
    } 

    (*tab)[*tailleL] = valeur;
    (*tailleL)++;
    return true;    
}


int chargerTable (char **mots , int nbrMots, int **tab, int *tailleP) {

    int  taille_logique      = 0;

    for(int i = 0; i < nbrMots; i++){
        int valeur = atoi(mots[i]);

        if(!ajouterTable(tab , &taille_logique , tailleP, valeur)){
            return -1;
        }
    }
    
    return taille_logique;

}

char* lireLigne () {
    char* ligne = NULL;
    int taille  = 0;
    int c;

    while((c = getchar()) != '\n' && c != EOF){
        char* tmp = realloc(ligne , (taille + 2) * sizeof(char));

        if(tmp == NULL){
            free(ligne);
            return NULL;
        }

        ligne = tmp;
        ligne[taille] = (char)c;
        taille++;
    }

    if(c == EOF && taille == 0){
        return NULL;
    }

    ligne[taille] = '\0';
    return ligne;
}

int main (int argc , char *argv[]) {

    int* tab = NULL;
    int tailleP = 0;
    int tailleL = 0;

    printf("Avant traitement :\n");
    printf("[table vide]\n\n");

    tailleL =  chargerTable(argv + 1 , argc - 1, &tab , &tailleP);

    imprimerTable("Table des arguments :\n" , tab , tailleL);
    printf("\n");

    printf("Entrez des entiers a ajouter a la table [un par ligne ; Ctrl-D pour terminer]:\n");

    char* ligne;
    while((ligne = lireLigne()) != NULL){
        int valeur = atoi(ligne);
        free(ligne);

        ajouterTable(&tab , &tailleL , &tailleP , valeur);
    }
    imprimerTable("Table completee :\n" , tab , tailleL);
    free(tab);
}