#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

int main() {

    int choix = 0;
    int nbLigne;
    int nbColonne;
    int profondeurBits;
    int **matrice = NULL;
    
    while(choix != 7){
        printf("MENU :\n");
        printf("1) Creation d'image avec valeurs aléatoires\n");
        printf("2) Création d'une image avec valeurs prédéfinies\n");
        printf("3) Affichage de l'image\n");
        printf("4) Changement de la taille de l'image\n");
        printf("5) Affichage de l'histogramme de l'image\n");
        printf("6) Suppression de l'image\n");
        printf("7) Quitter le programme\n");

        printf("Entrez votre choix :");
        scanf("%d", &choix);

        switch(choix){
            case 1:
            printf("Création d'une image avec valeurs aléatoires\n");

            printf("Entrez les dimensions de l'image (nombre de lignes puis de colonnes) :");
            scanf("%d %d",&nbLigne,&nbColonne);
            printf("Entrez la profondeur de bits de l'image :");
            scanf("%d" , &profondeurBits);

            matrice = malloc(nbLigne * sizeof(int *));

            if(matrice == NULL){
                exit (1);
            }

            for(int i = 0; i < nbLigne; i++){
                matrice[i] = malloc(nbColonne * sizeof(int));

                if(matrice[i] == NULL){
                  exit(1);
                }
            }

            srand(time(NULL));

            for(int i = 0; i < nbLigne; i++){
               for(int j = 0; j < nbColonne; j++){
                    matrice[i][j] = rand() % (int)pow(2, profondeurBits);
                }
            }

            // affichage de la matrice 
            for(int i = 0; i < nbLigne; i++){
               for(int j = 0; j < nbColonne; j++){
                   printf("%d " , matrice[i][j]);
                }
                printf("\n");
            }
             
            break;

            case 2:
            printf("Création d'une image avec valeurs prédéfinies\n");

            printf("Entrez les dimensions de l'image (nombre de lignes puis de colonnes) :");
            scanf("%d %d",&nbLigne,&nbColonne);
            printf("Entrez la profondeur de bits de l'image :");
            scanf("%d" , &profondeurBits);

            matrice = malloc(nbLigne * sizeof(int *));

            if(matrice == NULL){
                exit (1);
            }

            for(int i = 0; i < nbLigne; i++){
                matrice[i] = malloc(nbColonne * sizeof(int));

                if(matrice[i] == NULL){
                  exit(1);
                }
            }

            for(int i = 0; i < nbLigne; i++){
               for(int j = 0; j < nbColonne; j++){
                    int valeur = i + 1;
                    int max = (int)pow(2,profondeurBits) - 1;

                    if(valeur > max){
                        valeur = max;
                    }

                    matrice[i][j] = valeur;
                }
            }

            // affichage de la matrice 
            for(int i = 0; i < nbLigne; i++){
               for(int j = 0; j < nbColonne; j++){
                   printf("%d " , matrice[i][j]);
                }
                printf("\n");
            }

            break;
            
            case 3:
            printf("3) Affichage de l'image\n");

            if(matrice == NULL){
                printf("Aucune image en memoire , veuillez en creer une d'abord.\n");
            }else{
            // affichage de la matrice 
            for(int i = 0; i < nbLigne; i++){
               for(int j = 0; j < nbColonne; j++){
                   printf("%d " , *(*(matrice + i) + j));
                }
                printf("\n");
            }}

            break;

            case 4:
            printf("4) Changement de la taille de l'image\n");
            
            break;

            case 5:
            printf("5) Affichage de l'histogramme de l'image\n");
            break;

            case 6:
            printf("6) Suppression de l'image\n");
            break;

            case 7:
            printf("7) Quitter le programme\n");
            break;
        }
    }

    printf("\nPROGRAMME TERMINE.\n");
}