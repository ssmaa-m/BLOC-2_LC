/**
 * Programme permettant de gérer une collection de phrases uniques.
 * Les phrases sont stockées dans un tableau de chaînes de caractères.
 * 
 * Lancement: ./a.out <taille_initiale_de_la_collection>
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <strings.h>
#include <string.h>

// choix du menu
#define PRINT_CHOICE 1
#define ADD_CHOICE 2
#define SEARCH_CHOICE 3
#define CONCAT_CHOICE 4
#define EXIT_CHOICE 5

// constantes
#define TAILLE_MAX_PHRASE 50

void afficher_collection(char **col, int nbr_phrases);
bool lire_phrase(char* buffer, int n);
int rechercher_phrase(char **col, int nbr_phrases, char *phrase);
bool ajouter_phrase(char ***col, int *nbr_phrases, int *taille_col, char *phrase);
char* concatener_collection (char** col, int nbr_phrases);
void liberer_collection(char **col, int nbr_phrases);

int lire_entier(); // Fournie
int afficher_menu_retourne_choix(); // Fournie

// programme principal
int main(int argc, char* argv[]){
        
    if (argc != 2){
        printf("Usage: %s <taille_initiale_de_la_collection>\n", argv[0]);
        return(1);
    }
    
    // initialisation de la collection
    // TODO
    char **col;
    int tailleL = 0;
    int tailleP = atoi(argv[1]);
    
    col = malloc(tailleP * sizeof(char*));

    if(col == NULL){
        return 1;
    }

    // variables de boucle
    char buffer[TAILLE_MAX_PHRASE + 1];
    bool resulat = false;
    char* phrase;

    // boucle principale
    int choix = 0;
    while(choix < EXIT_CHOICE) {
        choix = afficher_menu_retourne_choix();
        switch (choix)
        {
        case PRINT_CHOICE:
            printf("La collection contient :\n");
            afficher_collection(col , tailleL);
            break;
            
        case ADD_CHOICE:
            printf("Entrez la phrase à ajouter: ");
            resulat = lire_phrase(buffer , TAILLE_MAX_PHRASE + 1);

            if(!resulat){
                printf("La phrase est trop longue ou vide\n");
            }else{
                ajouter_phrase(&col , &tailleL , &tailleP , buffer);
            }
            break;
            
        case SEARCH_CHOICE:
            printf("Entrez la phrase à rechercher: ");
            resulat = lire_phrase(buffer , TAILLE_MAX_PHRASE + 1);

            int n = rechercher_phrase(col , tailleL , buffer);
            if(n != -1){
                printf("La phrase est presente a l'indice %d\n" , n + 1);
            }else{
                printf("La phrase n'est pas presente.");
            }
            break;

        case CONCAT_CHOICE:
            printf("La concaténation de l'ensemble des phrases est:\n");
            phrase = concatener_collection(col , tailleL);
            printf("%s" , phrase);
            free(phrase);
            break;
        default:
            break;
        } // end switch
    } // end while

    // fermeture du programme
    liberer_collection(col , tailleL);
    
    printf("That's all folks!\n");
}

//=====================================================================

/** FONCTIONS A IMPLEMENTER **/

/**
 * PRE: col: tableau contenant nbr_phrases chaînes de caractères
 * POST: affiche les phrases et leur index+1 sur stdout
 */
void afficher_collection(char **col, int nbr_phrases){
    for(int i = 0; i < nbr_phrases; i++){
        printf("[%d] %s\n" , (i+1) , col[i]);
    }
} 

/**
 * PRE: buffer: tableau de caractères de taille n
 * POST: lit une phrase depuis l'entrée standard et stocke la phrase dans
 *       buffer si sa taille est inférieure à n-1 ; vide le buffer clavier sinon.
 *       Retire le '\n' si celui-ci est présent.
 * RES: renvoie true si la lecture s'est bien passée et si la chaîne n'est
 *      pas vide ; false sinon
 */
bool lire_phrase(char* buffer, int n){
    if(fgets(buffer , n , stdin) == NULL){
        return false;
    }

    if(buffer[0] == '\n'){
        return false;
    }

    int taille = strlen(buffer) - 1;
    if(buffer[taille] == '\n'){
        buffer[taille] = '\0';
    }else{
        while(getchar() != '\n');
        return false;
    }
    return true;
}

/**
 * PRE: col: tableau contenant nbr_phrases chaînes de caractères
 *      phrase: une chaîne de caractères à rechercher dans col
 * RES: renvoie l'indice de la première occurence de phrase trouvée dans col;
 *      -1 si la phrase n'est pas présente dans col
 * NOTE: cette fonction est sensible à la casse
 */
int rechercher_phrase(char **col, int nbr_phrases, char *phrase){

    for(int i = 0; i < nbr_phrases; i++){
        int cmp = strcmp(col[i] , phrase);
        if(cmp == 0){
            return i;
        }
    }
    return -1;

}

/**
 * PRE: col: tableau de longueur taille_col, contenant nbr_phrases chaînes de caractères
 *      phrase: une chaîne de caractères à ajouter à col
 * POST: la phrase est ajoutée à la fin de la collection col et nbr_phrases 
 *       est incrémenté si la phrase n'est pas déjà présente dans col.
 *       Si la collection est pleine avant l'ajout, sa taille taille_col est doublée
 *       et la taille de la collection est mise à jour.
 * RES: renvoie vrai si aucune erreur d'allocation ne s'est produite, faux sinon. 
 *      ( /!\ cette fonction renvoie donc vrai si la phrase est déjà présente dans la collection)
 */
bool ajouter_phrase(char ***col, int *nbr_phrases, int *taille_col, char *phrase){
    char** tableau    = *col;
    int    tailleL    = *nbr_phrases;
    int    tailleP    = *taille_col;

    if(rechercher_phrase(*col , *nbr_phrases , phrase) == -1){
        if(tailleL == tailleP){
            tailleP = tailleP * 2;
            tableau = realloc(tableau , tailleP * sizeof(char*));

            if(tableau == NULL){
                return false;
            }
        }
        tableau[tailleL] = malloc((strlen(phrase) + 1) * sizeof(char));
        strcpy(tableau[tailleL] , phrase);
        tailleL++;
    }
 
    *col         = tableau;
    *nbr_phrases = tailleL;
    *taille_col  = tailleP;
    return true;
}

/**
 * PRE: col: un tableau de nbr_phrases chaînes de caractères
 * RES: renvoie une chaîne de caractères contenant la concaténation de toutes 
 *      les phrases de col.
 *      La chaîne retournée a une taille physique égale à sa taille logique.
 *      Renvoie NULL si une erreur c'est produite.
 */
char* concatener_collection(char** col, int nbr_phrases){
    char* chaine = NULL;
    int taille   = 0;

    for(int i = 0; i < nbr_phrases; i++){
        taille += strlen(col[i]);
    }

    chaine = malloc((taille + 1) * sizeof(char));

    if(chaine == NULL){
        return NULL;
    }

    chaine[0] = '\0'; // oblige

    for(int i = 0; i < nbr_phrases; i++){
        strcat(chaine , col[i]);
    }
    chaine[taille] = '\0';
    return chaine;
}

/**
 * PRE: col: tableau contenant nbr_phrases chaînes de caractères
 * POST: libère la mémoire allouée à la collection col
 */
void liberer_collection(char **col, int nbr_phrases){

    for(int i = 0; i < nbr_phrases; i++){
        free(col[i]);
    }
    free(col);
}

// =====================================================================

/** FONCTIONS FOURNIES : NE PAS MODIFIER */

/**
 * RES: renvoie un entier lu à l'entrée standard
 */
int lire_entier() {
    int entier;
    scanf("%d", &entier);
    while (getchar() != '\n') ;
    return entier;
}

/**
 * POST: affiche le menu de l'application
 * RES: renvoie le choix entré par l'utilisateur
 */
int afficher_menu_retourne_choix(){
    printf("\033[1;36m\n");
    printf("%d. Afficher la collection\n", PRINT_CHOICE);
    printf("%d. Ajouter une phrase\n", ADD_CHOICE);
    printf("%d. Recherche d'une phrase\n", SEARCH_CHOICE);
    printf("%d. Concaténer l'ensemble des phrases\n", CONCAT_CHOICE);
    printf("%d. Quitter\n", EXIT_CHOICE);
    
    printf("Votre choix: ");
    int choix = lire_entier();
    printf("\n");
    printf("\033[0m");
    return choix;
}