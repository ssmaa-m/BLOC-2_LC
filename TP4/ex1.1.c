#include <stdlib.h>
#include <stdio.h>


int main () {

    int nl;
    int nc;

    printf("Hauteur :");
    scanf("%d", &nl);
    printf("Largeur :");
    scanf("%d", &nc); 

    
    char **m = (char**) malloc(nl * sizeof(char*));

    if(m == NULL){
        exit(1);
    }

    for(int i = 0; i < nl; i++){
        m[i] = (char*) malloc(nc * sizeof(char));
        if(m[i] == NULL) exit(1);
    }

    // ENSUITE POUR CHAQUE CASE ON MET .
    for(int i = 0; i < nl; i++){
        for(int j = 0; j < nc; j++){
            m[i][j] = '.';
        }
    }


    for(int i = 0; i < nl; i++){
        for(int j = 0; j < nc ; j++){
            printf("%c", m[i][j]);
        }
        printf("\n");
    }


    int colonne;
    char joueur = 'X'; // first joueur = x
    printf("Colonne joueur %c :" , joueur);

   while(scanf("%d", &colonne) != EOF && colonne != 0){

    colonne--;

    if(colonne < 0 || colonne >= nc){
        printf("Colonne invalide !\n");
        continue; // saute le reste du while et redemande une colonne 
    }

    int Firstcolonne = 0;
    for(int i = nl - 1; i >= 0; i--){
        if(m[i][colonne] == '.'){
            m[i][colonne] = joueur;
            Firstcolonne = 1;
            break;
        }
    }

    if(!Firstcolonne){
        printf("Colonne Pleine choisissez une autre :");
        continue;
    }


    for(int i = 0; i < nl; i++){
        for(int j = 0; j < nc; j++){
            printf("%c", m[i][j]);
        }
        printf("\n");
    }


    if(joueur == 'X'){
        joueur = 'O';
    }else joueur = 'X';

    printf("Colonne joueur %c :" , joueur);
   }


   for(int i = 0; i< nl; i++){
    free(m[i]);
   }
   free(m);

   printf("Fin du jeux !\n");
}