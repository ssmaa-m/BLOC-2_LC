#include <stdlib.h>
#include <stdio.h>

int main() {

    int nl;
    int nc;

    printf("Hauteur : ");
    scanf("%d", &nl);
    printf("Largeur : ");
    scanf("%d", &nc);

    // ALLOCATION 2D
    char **m = (char**) malloc(nl * sizeof(char*));
    if (m == NULL) exit(1);

    for (int i = 0; i < nl; i++) {
        m[i] = (char*) malloc(nc * sizeof(char));
        if (m[i] == NULL) exit(1);
    }

    // INITIALISATION DU TABLEAU
    for (int i = 0; i < nl; i++) {
        for (int j = 0; j < nc; j++) {
            m[i][j] = '.';
        }
    }

    // AFFICHAGE INITIAL
    for (int i = 0; i < nl; i++) {
        for (int j = 0; j < nc; j++) {
            printf("%c", m[i][j]);
        }
        printf("\n");
    }

    int colonne;
    char joueur = 'X';
    printf("Colonne joueur %c : ", joueur);

    while (scanf("%d", &colonne) != EOF && colonne != 0) {

        // AGRANDIR LE TABLEAU
        if (colonne > nc) {
            int new_nc = colonne;  // ex: colonne = 7 → on agrandit à 7

            for (int i = 0; i < nl; i++) {
                char *tmp = realloc(m[i], new_nc * sizeof(char));
                if (tmp == NULL) {
                    printf("Erreur reallocation\n");
                    exit(1);
                }

                m[i] = tmp;

                // Initialiser les nouvelles colonnes avec '.'
                for (int j = nc; j < new_nc; j++) {
                    m[i][j] = '.';
                }
            }

            nc = new_nc;
            printf("Tableau agrandi à %d colonnes.\n", nc);
        }

        // RÉDUIRE LE TABLEAU
        else if (colonne < 0) {
            int new_nc = -colonne;  // ex: -3 → 3 colonnes

            if (new_nc < nc) {

                for (int i = 0; i < nl; i++) {  
                    char *tmp = realloc(m[i], new_nc * sizeof(char));
                    if (tmp == NULL) {
                        printf("Erreur realloc\n");
                        exit(1);
                    }
                    m[i] = tmp;
                }
                
                nc = new_nc;
                printf("Tableau réduit à %d colonnes.\n", nc);
            } else {
                printf("Réduction ignorée : %d >= %d\n", new_nc, nc);
            }

            // Réafficher après réduction
            for (int i = 0; i < nl; i++) {
                for (int j = 0; j < nc; j++) {
                    printf("%c", m[i][j]);
                }
                printf("\n");
            }

            printf("Colonne joueur %c : ", joueur);
            continue;
        }

        // JEU NORMAL
        colonne--;

        if (colonne < 0 || colonne >= nc) {
            printf("Colonne invalide !\n");
            continue;
        }

        int Firstcolonne = 0;
        for (int i = nl - 1; i >= 0; i--) {
            if (m[i][colonne] == '.') {
                m[i][colonne] = joueur;
                Firstcolonne = 1;
                break;
            }
        }

        if (!Firstcolonne) {
            printf("Colonne pleine, choisissez une autre : ");
            continue;
        }

        // AFFICHAGE APRÈS CHAQUE COUP
        for (int i = 0; i < nl; i++) {
            for (int j = 0; j < nc; j++) {
                printf("%c", m[i][j]);
            }
            printf("\n");
        }

        // CHANGEMENT DE JOUEUR
        if (joueur == 'X')
            joueur = 'O';
        else
            joueur = 'X';

        printf("Colonne joueur %c : ", joueur);
    }

    // LIBÉRATION MÉMOIRE
    for (int i = 0; i < nl; i++) {
        free(m[i]);
    }
    free(m);

    printf("Fin du jeu !\n");
    return 0;
}
