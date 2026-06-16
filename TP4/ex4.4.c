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

            if(matrice == NULL){
                printf("Aucune image en memoire , veuillez en creer une d'abord.\n");
                break;
            }

            int newLignes , newColonne;
            printf("Entrez les nouvelles dimensions de l'image (nb lignes puis colonnes) :");
            scanf("%d %d" , &newLignes,&newColonne);

            if((newLignes > nbLigne && newColonne < nbColonne) || newColonne > nbColonne && newLignes < nbLigne){
                printf("Erreur augmenter ou diminuer les lignes et colonne et pas l'un des deux.\n");
                break;
            }

            // REDIMENSIONE LE TABLEAU DE POINTEUR
            int **temp = realloc(matrice, newLignes * sizeof(int *));

            if(temp == NULL){
                printf("Erreur : realloc sur les lignes echouée (null).\n");
                break;
            }
            matrice = temp;

            int limite;
            if(newLignes < nbLigne){
                limite = newLignes;
            }else{
                limite = nbLigne;
            }

            for(int i = 0; i < limite; i++){
                // on realloc chaque ligne
                int *tempLigne = realloc(matrice[i], newColonne * sizeof(int));

                if(tempLigne == NULL){
                    printf("Erreur realloc sur la ligne %d a echoué.\n" , i),
                    exit(1);
                }

                matrice[i] = tempLigne;

                //LES COLONNES SONT GERE A L'INTERIEUR DE CHAQUE LIGNE
                if(newColonne > nbColonne){
                    for(int j = nbColonne; j < newColonne; j++){
                        matrice[i][j] = 0;
                    }
                }
            }

            // SI ON AJOUTE DES LIGNES!! 
            if(newLignes > nbLigne){
                for(int i = nbLigne ; i < newLignes; i++){
                    matrice[i] = malloc(newColonne * sizeof(int));
                    if(matrice[i] == NULL){
                        printf("Erreur malloc pour la nouvelle ligne %d.\n", i);
                        exit(1);
                    }

                    for(int j = 0; j < newColonne; j++){
                        matrice[i][j] = 0;
                    }
                }
            }

            // SI ON RETIRE DES LIGNES
            if(newLignes < nbLigne){
                for(int i = newLignes; i < nbLigne; i++){
                    free(matrice[i]);
                }
            }

            nbLigne = newLignes;
            nbColonne = newColonne;
            printf("✅ Taille de l'image changée avec succès.\n");
            break;

            case 5:
            printf("5) Affichage de l'histogramme de l'image\n");

            if(matrice == NULL){
                printf("Aucune image en memoire , veuillez en creer une d'abord.\n");
                break;
            }

            int tailleCase = (int)pow(2, profondeurBits);

            int *histogramme = malloc(tailleCase * sizeof(int));

            for(int i = 0; i < tailleCase; i++){
                histogramme[i] = 0;
            }

            // on parcour l'image 
            for(int i = 0; i < nbLigne; i++){
                for(int j = 0; j < nbColonne; j++){
                    int pixel = matrice[i][j];
                    histogramme[pixel]++; // on compte ce pixel
                }
            }

            int totalPixel = 0;
            for(int i = 0; i < tailleCase; i++){
                if(histogramme[i] > 0){
                    printf("Valeur %d : %d pixels\n", i , histogramme[i]);
                }
                totalPixel += histogramme[i];
            }

            printf("Nombre total de pixels : %d\n" , totalPixel);
            free(histogramme);
            break;

            case 6:
            printf("6) Suppression de l'image\n");

            if(matrice == NULL){
                printf("Aucune image en memoire , veuillez en creer une d'abord.\n");
                break;
            }

            for(int i = 0; i < nbLigne; i++){
                free(matrice[i]);
            }

            free(matrice);
            matrice = NULL;
            break;

            case 7:
            printf("7) Quitter le programme\n");

            if(matrice != NULL){
                for(int i = 0; i < nbLigne; i++){
                    free(matrice[i]);
                }
                free(matrice);
                matrice = NULL;
                printf("Memoire libere avec succes avant de quitter.\n");
            }

            printf("Au revoir\n");
            choix = 7;
            break;
        }
    }

    printf("\nPROGRAMME TERMINE.\n");
}