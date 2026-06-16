#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n;
    int m;

    printf("Entrez le nombre de lignes : ");
    scanf("%d", &n);
    printf("Entrez le nombre de colonnes : ");
    scanf("%d", &m);

    char hasard[n][m];

    srand(time(NULL));


    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            hasard[i][j] = (char)('A' + (int)(rand() / (RAND_MAX + 1.0) * ('Z' - 'A' + 1)));
        }
    }

   
    printf("\nTable remplie avec des lettres au hasard :\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%c ", hasard[i][j]);
        }
        printf("\n");
    }
}
