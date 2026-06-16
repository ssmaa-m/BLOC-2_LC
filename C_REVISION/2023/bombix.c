#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#define TAILLE_PSEUDONYME 50

// Déclaration des fonctions fournies
void initPlateau(char** p, int n, int m, int nbRochers);
int  entierAleatoire(int min, int max);
void afficherPlateau(char** p, int n, int m);

// Déclarations des fonctions à compléter
char** creerPlateau(int n, int m);
int nbRochers(char** p, int n, int m);
void placerUnRocher(char** p, int n, int m);
bool supprimerColonne(char*** p, int n, int *m, int colonne);
// TODO: signature de supprimerLigne
bool supprimerLigne(char*** p , int *n, int m , int ligne);

//*********************
// PROGRAMME PRINCIPAL
//*********************

int main (int argc, char* argv[]) {
    // Vérification des arguments du programme
    if (argc != 3) {
        printf("Erreur: les deux dimensions du plateau de jeu doivent être fournis en arguments\n");
        exit(1);
    }
    
    // Récupération des dimensions du plateau de jeu
    int nl = atoi(argv[1]);
    int nc = atoi(argv[2]);
    
    // Lecture du pseudonyme du joueur
    char pseudonyme[TAILLE_PSEUDONYME];

    printf("Entrez votre pseudonyme :\n");
    if(fgets(pseudonyme , TAILLE_PSEUDONYME , stdin) != NULL){

        int taille_pseudonyme = strlen(pseudonyme) - 1;
      
        if(taille_pseudonyme > 0 && pseudonyme[taille_pseudonyme] == '\n'){
            pseudonyme[taille_pseudonyme] = '\0';
        }
    }

 
    // Création du plateau de jeu
    // TODO (appeler creerPlateau)
    char** plateau = creerPlateau(nl , nc);

    if(plateau == NULL){
        return 1;
    }
    // Initialisation du plateau en plaçant nl*nc/3-1 rochers aléatoires 'R'
    srand((unsigned) time(NULL));
    int nbr = ((nl * nc) / 3) - 1;
    // TODO (appeler initPlateau)
    initPlateau(plateau , nl , nc , nbr);

    // Boucle de jeu
    int nb_rocher_detruit = 0;
    int nb_bombe_placer = 0;

    
    while (nbRochers(plateau , nl , nc) > 0 && nl >= 3 && nc >= 3) {

        if(nbRochers(plateau , nl , nc) == (nl * nc)){
            printf("Le plateau est plein\n");
            break;
        }

        afficherPlateau(plateau , nl , nc);

        // Placement d'un rocher aléatoire 'R'
        printf("Ajout d'un rocher sur le plateau:\n");
        // TODO (appeler placerUnRocher)
        placerUnRocher(plateau , nl , nc);

        // Saisie des coordonnées de la bombe
        printf("Entrez les coordonnées de votre bombe: ");
        int l;
        int c;

        // SI CTRL-D
        if(scanf("%d %d" , &l , &c) == EOF){
            break;
        }

        l--;
        c--;
        
        // Placement de la bombe 'X'
        if(plateau[l][c] != ' '){
            printf("La case est occupée :\n");
            continue;
        }else{
            int avant_explosion = nbRochers(plateau , nl , nc);
            plateau[l][c] = 'X';
            nb_bombe_placer++;
        }

        afficherPlateau(plateau , nl , nc);

        // Explosion de la bombe
        // TODO (appeler supprimerLigne et supprimerColonne)
        bool resultatLigne = supprimerLigne(&plateau , &nl , nc , l);
        bool resultatColonne = supprimerColonne(&plateau , nl , &nc , c);

        if(!resultatLigne || !resultatColonne){
            break;
        }

        printf("Après explosion de la bombe:\n");
        int apres = nbRochers(plateau , nl , nc);
        nb_rocher_detruit = nb_rocher_detruit + (avant_explosion - apres);
        afficherPlateau(plateau , nl , nc);
        
    }
    // Affichage des statistiques
    int nbrRocher = nbRochers(plateau , nl , nc);

    if(nbrRocher == 0){
        printf("Bravo %s tu as gagné !\n" , pseudonyme);
    }else{
        printf("Perdu !");
    }

    printf("Nombre de bombe placées : %d\n" , nb_bombe_placer);
    printf("Nombre de rocher restant : %d\n" , nbrRocher);
    printf("Nombre de rocher detruit : %d\n" , nb_rocher_detruit);

    for(int i = 0 ; i < nl; i++){
        free(plateau[i]);
    }
    
    free(plateau);

}


//***********************
// FONCTIONS A COMPLETER
//***********************

/**
 * PRE: n,m: entiers positifs
 * RES: renvoie un tableau de dimensions n x m où les éléments sont 
 *      initialisés avec des espaces ; NULL si une erreur s'est produite
 *      (le tableau renvoyé est dynamique et devra être libéré)
 */
char** creerPlateau (int n, int m) {
    char** plateau = malloc(n * sizeof(char*));

    if(plateau == NULL){
        return NULL;
    }

    for(int i = 0; i < n ; i++){
        plateau[i] = malloc(m * sizeof(char));

        if(plateau[i] == NULL){
            return NULL;
        }
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            plateau[i][j] = ' ';
        }
    }

    return plateau;
}

/**
 * Compte le nombre de rochers dans le plateau
 * PRE: p: plateau de dimensions n x m
 * RES: renvoie le nombre de cases du plateau p qui sont occupées 
 *      par un rocher 'R'
 */
int nbRochers (char** p, int n, int m) {
    int nbr = 0;
    for(int i = 0; i < n ; i++){
        for(int j = 0; j < m; j++){
            if(p[i][j] == 'R'){
                nbr++;
            }
        }
    }

    return nbr;
}

/**
 * Place aléatoirement un rocher dans le plateau
 * PRE: p: plateau de dimensions n x m contenant au moins une case vide
 *         (càd différente de 'R')
 * POST: un rocher 'R' a été placé aléatoirement dans une case vide de p
 */
void placerUnRocher (char** p, int n, int m) {
    while(1){

        int ligne = entierAleatoire(0 , n - 1);
        int colonne = entierAleatoire(0 , m - 1);

        if(p[ligne][colonne] == 'R'){
            continue;
        }

        p[ligne][colonne] = 'R';
        break;
    }
}

/**
 * Supprime une ligne du plateau
 * PRE: p: plateau contenant n lignes, t.q. n > 1
 *      ligne: indice de ligne t.q. 0 <= ligne < n
 * POST: la ligne d'indice ligne de p a été supprimée et n décrémenté de 1;
 *       p comporte n lignes physiquement en mémoire (taille physique = taille logique)
 * RES: renvoie vrai si la taille physique du tableau a bien été modifiée; faux sinon
 */
 bool supprimerLigne(char*** p , int *n , int m, int ligne ) {
    char** plateau = *p;
    int    nL = *n;

    free(plateau[ligne]);

    for(int i = ligne ; i < nL - 1; i++){
        plateau[i] = plateau[i+1]; 
    }

    nL--;
    plateau = realloc(plateau , nL * sizeof(char*));

    if(plateau == NULL){
        return false;
    }
    
    *p = plateau;
    *n = nL;
    return true;
 }


/**
 * TODO specs
 */
bool supprimerColonne (char*** p, int n, int *m, int colonne) {
    (*m)--;
    for (int i=0; i<n; i++) {
        // Suppression de la colonne d'indice colonne dans la ligne i
        for (int j=colonne; j<*m; j++)
            (*p)[i][j] = (*p)[i][j+1];
        // Mise à jour des dimensions physiques de la ligne i
        (*p)[i] = realloc((*p)[i], *m * sizeof(char));
        if ((*p)[i] == NULL)
            return false;
    }
    return true;
}


//*************************************
// FONCTIONS FOURNIES (NE PAS MODIFIER)
//*************************************

/**
 * Place aléatoirement un rocher dans le plateau
 * PRE: p: plateau de dimensions n x m contenant au moins nbR cases vides
 *         (càd différente de 'R')
 *      nbR: le nombre de rochers à placer dans le plateau p
 * POST: nbR rochers 'R' ont été placés aléatoirement dans des cases vides de p
 */
void initPlateau (char** p, int n, int m, int nbR) {
    for (int i=0; i<nbR; i++)
        placerUnRocher(p,n,m);
}

/**
 * Génère une valeur entière aléatoire dans un intervalle
 * PRE: min, max: valeurs entières t.q. min < max
 * RES: renvoie une valeur entière aléatoire dans l'intervalle [min,max]
 */
int entierAleatoire (int min, int max) {
    return min + (int)(rand()/(RAND_MAX+1.0)*(max-min+1));
}

enum {BLACK_TEXT=30,RED_TEXT,GREEN_TEXT,YELLOW_TEXT,BLUE_TEXT,PURPLE_TEXT,CYAN_TEXT,WHITE_TEXT};
#define colorOn(mode,textColor) printf("\033[%d;%dm",mode,textColor)   // mode: 0 normal ; 1 bold
#define colorOff() printf("\033[0m");  // text color reset

/**
 * Affiche le plateau de jeu
 * PRE: p: plateau de dimensions n x m
 * POST: p a été affiché en indiquant les numéros des lignes et des colonnes
 */
void afficherPlateau (char** p, int n, int m) {
    colorOn(1,PURPLE_TEXT);
    printf("\n    ");
    for (int c=0; c<m; c++)
        printf("%3i", c+1);
    printf("\n     ");
    for (int c=0; c<m; c++)
        printf("---");
    printf("\n");
    for (int l=0; l<n; l++) {
        printf("%3i |", l+1);
        colorOn(1,CYAN_TEXT);
        for (int c=0; c<m; c++) {
            if (p[l][c] == 'X') {
                colorOn(1,YELLOW_TEXT);
                printf(" %c ", p[l][c]);
                colorOn(1,CYAN_TEXT);
            }
            else {
                printf(" %c ", p[l][c]);
            }
        }
        colorOn(1,PURPLE_TEXT);
        printf("| %i\n", l+1);
    }
    printf("     ");
    for (int c=0; c<m; c++)
        printf("---");
    printf("\n    ");
    for (int c=0; c<m; c++)
        printf("%3i", c+1);
    printf("\n\n");
    colorOff();
}