#include <stdio.h>
#include <stdlib.h>

int main () {

    int H;
    int L;
    printf("Hauteur = ");
    scanf("%d" , &H);
    printf("Largeur = ");
    scanf("%d" , &L);

    char** tableau;
    tableau = (char**) malloc(H * sizeof(char*));

    if(tableau == NULL){
        exit(1);
    }

    for(int i = 0; i < H; i++){
        tableau[i] = (char*) malloc(L * sizeof(char));

        if(tableau[i] == NULL){
            exit(1);
        }
    }

    for(int i = 0; i < H; i++){
        for(int j = 0; j < L; j++){
            tableau[i][j] = '.';
        }
    }

    char Joueur = 'X';
    int colonne;

    while(1){

        if(Joueur == 'X'){
            printf("Colonne joueur X :");
            scanf("%d" , &colonne);
        }else{
            printf("Colonne joueur O :");
            scanf("%d" , &colonne);
        }

        if(colonne == 0){
            exit(1);
        }

        // car tableau commence a 0 donc si je veux la colonne 3 je dois dire 2 au tableau ! 
        colonne--;

        // sert a savoir si la palce est libre !
        int place = 0;
        for(int i = H - 1; i >= 0; i--){
            // trouve la premiere case vide
            if(tableau[i][colonne] == '.'){
                tableau[i][colonne] = Joueur;
                place = 1;
                break;
            }
        }

        if(!place){
            printf("Colonne pleine !\n");
            continue;
        }

        for(int i = 0; i < H; i++){
            for(int j = 0; j < L; j++){
                printf("%c" , tableau[i][j]);
            }
            printf("\n");
        }

        if(Joueur == 'X'){
            Joueur = 'O';
        }else{
            Joueur = 'X';
        }
    }

    for(int i = 0; i < H; i++){
        free(tableau[i]);
    }
    free(tableau);
}