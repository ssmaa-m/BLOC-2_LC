/**
 * Playlist Manager - Examen blanc Langage C
 * Lancement: ./a.out <taille_initiale>
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <strings.h>

/* ================= CONSTANTES ================= */

#define MAX_TITLE_LENGTH 60

#define PRINT_CHOICE   1
#define ADD_CHOICE     2
#define SEARCH_CHOICE  3
#define MERGE_CHOICE   4
#define EXIT_CHOICE    5

/* ================= PROTOTYPES ================= */

void afficher_playlist(char **playlist, int nbr_titles);
bool lire_titre(char *buffer, int size);
int rechercher_titre(char **playlist, int nbr_titles, char *title);
bool ajouter_titre(char ***playlist, int *nbr_titles, int *taille_playlist, char *title);
char *fusionner_playlist(char **playlist, int nbr_titles);
void liberer_playlist(char **playlist, int nbr_titles);

/* Fonctions fournies */
int lire_entier();
int afficher_menu();

/* ================= MAIN ================= */

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s <taille_initiale_playlist>\n", argv[0]);
        return 1;
    }

    /* ================= INITIALISATIONS ================= */
    /* TODO:
       - récupérer la taille initiale via argv
       - initialiser la playlist
       - initialiser les compteurs
       - déclarer les buffers nécessaires
    */

    int tailleP = atoi(argv[1]);
    int tailleL = 0;
    char** playlist = malloc(tailleP * sizeof(char*));

    if(playlist == NULL){
        return 1;
    }

    char buffer[MAX_TITLE_LENGTH + 1];
    bool resultat = false;


    int choix = 0;

    while (choix != EXIT_CHOICE) {
        choix = afficher_menu();

        switch (choix) {

        case PRINT_CHOICE:
            afficher_playlist(playlist , tailleL);
            break;

        case ADD_CHOICE:
            printf("Entrez le titre à ajouter: ");
            resultat = lire_titre(buffer , MAX_TITLE_LENGTH + 1);

            if(!resultat){
                return 1;
            }

            resultat = ajouter_titre(&playlist , &tailleL , &tailleP , buffer);

            if(!resultat){
                return 1;
            }else{
                printf("Titre ajouter avec succes\n");
            }

        case SEARCH_CHOICE:
            printf("Entrez le titre à rechercher: ");

            resultat = lire_titre(buffer , MAX_TITLE_LENGTH + 1);

            if(!resultat){
                return 1;
            }

            int indice = 0;

            indice = rechercher_titre(playlist , tailleL , buffer);

            if(indice == -1){
                printf("Le titre n'est pas disponible\n");
            }else{
                printf("Le titre existe a l'indice %d\n" , indice);
            }

            break;

        case MERGE_CHOICE: {
            char* phrase = fusionner_playlist(playlist , tailleL);
            printf("%s" , phrase);
            break;
        }

        case EXIT_CHOICE:
            liberer_playlist(playlist , tailleL);
            break;
        }
    }
    printf("Playlist fermée. À la prochaine 🎧\n");
    return 0;
}

/* ================= FONCTIONS À IMPLÉMENTER ================= */

/**
 * PRE: playlist contient nbr_titles titres
 * POST: affiche chaque titre précédé de son numéro (à partir de 1)
 */
void afficher_playlist(char **playlist, int nbr_titles) {
    for(int i = 0; i < nbr_titles ; i++){
        printf("[%d] %s\n" , (i + 1) , playlist[i]);
    }
}

/**
 * PRE: buffer est un tableau de taille size
 * POST: lit une ligne depuis stdin, enlève le '\n'
 * RES: true si lecture valide et chaîne non vide
 */
bool lire_titre(char *buffer, int size) {
    if(fgets(buffer , size , stdin) == NULL){
        return false;
    }
    int taille = strlen(buffer) - 1;

    if(buffer[taille] == '\n'){
        buffer[taille] = '\0';
    }else{
        while(getchar() != '\n');
        return false;
    }

    if(buffer[0] == '\0'){
        return false;
    }
    return true;
}

/**
 * RES: retourne l’indice du titre trouvé, -1 sinon
 */
int rechercher_titre(char **playlist, int nbr_titles, char *title) {
    for(int i = 0; i < nbr_titles ; i++){
        if(strcmp(playlist[i] , title) == 0){
            return i;
        }
    }
    return -1;
}

/**
 * POST:
 * - ajoute title si absent
 * - double la taille si nécessaire
 * - fait une copie profonde
 */
bool ajouter_titre(char ***playlist, int *nbr_titles, int *taille_playlist, char *title) {
    char** tableau = *playlist;
    int tailleL    = *nbr_titles;
    int tailleP    = *taille_playlist;

    if(rechercher_titre(tableau , tailleL , title) == -1){
        if(tailleL == tailleP){
            tailleP = tailleP * 2;
            tableau = realloc(tableau , tailleP * sizeof(char*));
            if(tableau == NULL){
                return false;
            }
        }

        tableau[tailleL] = malloc(strlen(title) + 1 * sizeof(char));

        if(tableau[tailleL] == NULL){
            return false;
        }

        strcpy(tableau[tailleL] , title);
        tailleL++;
    }

    *playlist        = tableau;
    *nbr_titles      = tailleL;
    *taille_playlist = tailleP;
    return true;
}

/**
 * RES: retourne une chaîne contenant la concaténation
 *      de tous les titres (taille exacte)
 */
char *fusionner_playlist(char **playlist, int nbr_titles) {
    int taille_phrase = 0;

    for(int i = 0; i < nbr_titles; i++){
        taille_phrase = taille_phrase + strlen(playlist[i]);
    }

    char* phrase = malloc((taille_phrase + 1) * sizeof(char));

    if(phrase == NULL){
        return NULL;
    }

    phrase[0] = '\0';

    for(int i = 0; i < nbr_titles; i++){
        strcat(phrase , playlist[i]);
    }

    phrase[taille_phrase] = '\0';

    return phrase;
}

/**
 * POST: libère toute la mémoire
 */
void liberer_playlist(char **playlist, int nbr_titles) {
    for(int i = 0; i < nbr_titles; i++){
        free(playlist[i]);
    }
    free(playlist);
}

/* ================= FONCTIONS FOURNIES ================= */

int lire_entier() {
    int x;
    scanf("%d", &x);
    while (getchar() != '\n');
    return x;
}

int afficher_menu() {
    printf("\n");
    printf("1. Afficher la playlist\n");
    printf("2. Ajouter un titre\n");
    printf("3. Rechercher un titre\n");
    printf("4. Fusionner la playlist\n");
    printf("5. Quitter\n");
    printf("Votre choix: ");
    return lire_entier();
}
