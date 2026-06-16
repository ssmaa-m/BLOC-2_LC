#include <stdio.h>
#include <stdlib.h>

#define MAX 50

int main (){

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

    char tabColonne[MAX][MAX];
    char lettreColonne = 'A';

    for(int j = 0; j < n; j++){
        for(int i = 0; i < m; i++){
            tabColonne[i][j] = lettreColonne;
            lettreColonne++;

            if(lettreColonne > 'Z'){
                lettreColonne = 'A';
            }

            printf("%c" , tabColonne[i][j]);
        }
        printf("\n");
    }


    for(int i = 0; i < m; i++){
        for(int j = 0 ; j < n; j++){
            if(tabLigne[i][j] == tabColonne[i][j]){
                printf("%c en ligne %d et %c en colonne %d" , tabLigne[i][j] , i , tabColonne[i][j] , j);
            }
        }
        printf("\n");
    }





}
