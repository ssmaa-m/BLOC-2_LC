#include <stdio.h>

int main(){
    
    int n;
    int m;

    printf("Entrez un nombre de lignes :");
    scanf("%d" , &n);
    printf("Entrez un nombre de colonnes : ");
    scanf("%d" , &m);

    char ligne[n][m];
    char colonne[n][m];

    char lettre;

    lettre = 'A';
    for(int i = 0 ; i < n; i++){
        for(int j = 0; j < m; j++){
            ligne[i][j] = lettre;
            lettre++;

            if(lettre > 'Z'){
                lettre = 'A';
            }
        }
    }

    printf("\n Table remplie ligne par ligne :\n");
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j ++){
            printf("%c ", ligne[i][j]);
        }
        printf("\n");
    }

    lettre = 'A';
    for(int j = 0; j < m; j++){
        for(int i = 0; i < n; i++){
            colonne[i][j] = lettre;
            lettre++;

            if(lettre > 'Z'){
                lettre = 'A';
            }
        }
    }

    printf("\nTable remplie colonne par colonne :\n");
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            printf("%c ", colonne[i][j]);
        }
        printf("\n");
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(ligne[i][j] == colonne[i][j]){
                printf("%c en ligne %d et colonne %d\n" , ligne[i][j], i , j);
            }
        }
    }

}

