#include<stdio.h>

int main(){
    int n;
    int m;

    printf("Entrez un nombre de lignes :");
    scanf("%d" , &n);
    printf("Entrez un nombre de colonnes : ");
    scanf("%d" , &m);

    char table[n][m];
    char lettre = 'A';

    for(int i = 0 ; i < n; i++){
        for(int j = 0; j < m; j++){
            table[i][j] = lettre;
            lettre++;

            if(lettre > 'Z'){
                lettre = 'A';
            }
        }
    }

    // affichage 
    printf("\n Table remplie ligne par ligne :\n");
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j ++){
            printf("%c ", table[i][j]);
        }
        printf("\n");
    }

}