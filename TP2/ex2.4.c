#include <stdio.h>
#include <stdlib.h>
#include <time.h> 

int main() {
    int n;
    int m;

    printf("Entrez un nombre de lignes : ");
    scanf("%d", &n);
    printf("Entrez un nombre de colonnes : ");
    scanf("%d", &m);

    char hasard[n][m];
    srand(time(NULL));


    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            hasard[i][j] = (char)('A' + (int)(rand() / (RAND_MAX + 1.0) * ('Z' - 'A' + 1)));
        }
    }

    printf("\nTable remplie ligne par ligne :\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%c ", hasard[i][j]);
        }
        printf("\n");
    }

    printf("\nFréquence des lettres par ligne :\n");


    printf("          ");
    for (char lettre = 'A'; lettre <= 'Z'; lettre++) {
        printf("%c ", lettre);
    }
    printf("\n");


    for (int i = 0; i < n; i++) {
        int frequence[26] = {0};

        for (int j = 0; j < m; j++) {
            char c = hasard[i][j];
            frequence[c - 'A']++;
        }

        printf("Ligne %d : ", i + 1);
        for (int k = 0; k < 26; k++) {
            printf("%d ", frequence[k]);
        }
        printf("\n");
    }
}
