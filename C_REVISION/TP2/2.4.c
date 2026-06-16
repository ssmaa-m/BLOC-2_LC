#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 50

int main (){

    srand(time(NULL));

    int m;
    int n;

    printf("ENTREZ LE NOMBRE DE LIGNE :\n ");
    scanf("%d", &m);
    printf("ENTREZ LE NOMBRE DE COLONNE :\n");
    scanf("%d", &n);

    char tabLigne[MAX][MAX];
    char lettre = 'A';
    for(int i = 0; i < m; i++){
        for(int j = 0; j < n; j++){
            tabLigne[i][j] = lettre;
            lettre++;

            if(lettre > 'Z'){
                lettre = 'A';
            }

            printf("%c" , tabLigne[i][j]);
        }
        printf("\n");
    }

    printf("\n");

    char tab2[MAX][MAX];

    for(int i = 0; i < m; i++){
        for(int j = 0; j < n; j++){
            tab2[i][j] = 'A' + (int)(rand()/(RAND_MAX + 1.0) * ('Z' - 'A' + 1));

            printf("%c" , tab2[i][j]);
        }
        printf("\n");
    }

    printf("\n");

    for(int i = 0; i < m; i++){

        // A chaque ligne on reinitialise le tableau a 0
        int frequence[26] = {0};

        for(int j = 0; j < n; j++){
            char c = tab2[i][j];
            // code ASCI A == 65 donc lettre - 65 lui donne son indice
            int index = c - 'A';
            frequence[index]++;
        }

        printf("Ligne %d : ", i+1);

        for(int k = 0; k < 26; k++){
            printf("%d ", frequence[k]);
        }

        printf("\n");

    }
}
