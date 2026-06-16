
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main () {


    int choix = 0;
    // on definie les attribut ici comme ca pour chaque case on recupere la version du precedent !!
    int nbLigne;
    int nbColonne;
    int profondeurBits;
    int valeursMax;
    int valeursMin;
    int** matrice = NULL;

    while(choix != 7){

        printf("\nMENU :\n");
        printf(" 1) Création d'image avec valeurs aléatoires\n");
        printf(" 2) Création d'une image avec valeurs prédéfinies\n");
        printf(" 3) Affichage de l'image\n");
        printf(" 4) Changement de la taille de l'image\n");
        printf(" 5) Affichage de l'histogramme de l'image\n");
        printf(" 6) Suppression de l'image\n");
        printf(" 7) Quitter le programme\n");

        printf("Entrez votre choix :");
        scanf("%d" , &choix);

        switch (choix) {
            case 1 : {

                printf("Entrez les dimensions de l'image (nombre de lignes puis de colonnes ) : ");

                scanf("%d" , &nbLigne);
                scanf("%d" , &nbColonne);

                printf("Entrez la profondeur de bits de l'image :");
                scanf("%d" , &profondeurBits);

                matrice = (int** )malloc(nbLigne * sizeof(int*));

                if(matrice == NULL){
                    printf("Erreur d'allocation de ligne");
                    choix = 7;
                    continue;
                }

                for(int i = 0; i < nbLigne; i++){
                    matrice[i] = (int*) malloc(nbColonne * sizeof(int));

                    if(matrice[i] == NULL){
                        printf("Erreur d'allocation de colonne");
                        choix = 7;
                        continue;
                    }
                }

                printf("Création d'une image (%d , %d) de profondeur de bits %d avec des valeurs aléatoires pour les pixels\n" , nbLigne , nbColonne , profondeurBits);

                valeursMin = 0;
                valeursMax = pow(2, profondeurBits) - 1;

                for(int i = 0; i < nbLigne; i++){
                    for(int j = 0; j < nbColonne; j++){
                        matrice[i][j] = valeursMin + (int) (rand()/(RAND_MAX + 1.0) * (valeursMax - valeursMin + 1));
                    }
                }
                break;
            }


            case 2 :

                printf("Entrez les dimensions de l'image (nombre de lignes puis de colonnes ) : ");

                scanf("%d" , &nbLigne);
                scanf("%d" , &nbColonne);

                printf("Entrez la profondeur de bits de l'image :");
                scanf("%d" , &profondeurBits);

                matrice = (int** )malloc(nbLigne * sizeof(int*));

                if(matrice == NULL){
                    printf("Erreur d'allocation de ligne");
                    choix = 7;
                    continue;
                }

                for(int i = 0; i < nbLigne; i++){
                    matrice[i] = (int*) malloc(nbColonne * sizeof(int));

                    if(matrice[i] == NULL){
                        printf("Erreur d'allocation de colonne");
                        choix = 7;
                        continue;
                    }
                }

                printf("Création d'une image (%d , %d) de profondeur de bits %d avec des valeurs prédéfinies pour les pixels\n" , nbLigne , nbColonne , profondeurBits);

                valeursMax = pow(2, profondeurBits) - 1;

                for(int i = 0; i < nbLigne; i++){
                    for(int j = 0; j < nbColonne; j++){

                        int valeur = i + 1;

                        if(valeur > valeursMax){
                            valeur = valeursMax;
                        }

                        matrice[i][j] = valeur;
                    }
                }

               break;
            case 3 : 
                
                printf("Affichage de l'image :\n");

                int** ptrLigne = matrice;
                

                for(int i = 0; i < nbLigne; i++){

                    int* ptrColonne = *ptrLigne;

                    for(int j = 0; j < nbColonne; j++){
                        printf("%3d " , *ptrColonne);
                        ptrColonne++;
                    }
                    printf("\n");
                    ptrLigne++;
                }
               break;
            case 4 : 

               if(matrice == NULL){
                printf("Aucune matrice a redimensionner.\n");
                break;
               }
               
               int newNbLigne;
               int newNbColonne;
               printf("Entrez les nouvelles dimensions de l'image (nombre de lignes puis de colonnes) : ");
               scanf("%d" , &newNbLigne);
               scanf("%d" , &newNbColonne);

                if((newNbLigne < nbLigne && newNbColonne > nbColonne ) || (newNbLigne > nbLigne && newNbColonne < nbColonne)){
                    printf("Erreur vous devez faire sois un agrandissement sois un découpage.\n");
                    printf("Recommencer !.\n");
                    break;
                }

                int** newMatrice = malloc(newNbLigne * sizeof(int*));

                if(newMatrice == NULL){

                    printf("Erreur allocation");
                    choix = 7;
                    continue;
                }

                for(int i = 0; i < newNbLigne; i++){
                    newMatrice[i] = malloc(newNbColonne * sizeof(int));

                    if(newMatrice[i] == NULL){
                        printf("Erreur allocation");
                        choix = 7;
                        continue;
                    }
                }


                for(int i = 0; i < newNbLigne; i++){
                    for(int j = 0; j < newNbColonne; j++){
                        // si on copie dans une zone qui existais deja on copie seulement
                        if(i < nbLigne && j < nbColonne){
                            newMatrice[i][j] = matrice[i][j];
                        }else{
                             // si la zone n'etait pas connue alors on remplace avec des 0
                            newMatrice[i][j] = 0;
                        }
                        
                    }
                }

                    // on doit libere l'ancienne matrice
                    for(int i = 0; i < nbLigne; i++){
                        free(matrice[i]);
                    }
                    free(matrice);
                    

                    matrice = newMatrice;
                    nbLigne = newNbLigne;
                    nbColonne = newNbColonne;

                break;
            case 5 : {

                if(matrice == NULL){
                    printf("Aucune image a analyser.\n");
                    break;
                }

                int taille = pow(2 , profondeurBits);
                int* histogramme = malloc(taille * sizeof(int));

                for(int i = 0; i < taille; i++){
                    histogramme[i] = 0;
                }

                for(int i = 0; i < nbLigne; i++){
                    for(int j = 0; j < nbColonne; j++){
                        int valeur = matrice[i][j];
                        histogramme[valeur]++;
                    }

                }

                for(int i = 0; i < taille; i++){
                    printf("#pixels de valeur %d : %d\n" , i , histogramme[i]);
                }

                printf("\n");

                int somme = 0;
                for(int i = 0; i < taille; i++){
                    somme += histogramme[i];
                }

                printf("Nombre de pixels dans l'image : %d" , somme);

            }


               break;
            case 6 : {

                if(matrice == NULL){
                    printf("Aucune image a supprimer.\n");
                    break;
                }

                for(int i = 0; i < nbLigne; i++){
                    free(matrice[i]);
                } 
                free(matrice);

                matrice = NULL;
                nbLigne = 0;
                nbColonne = 0;
                
                break;
            }
        }
    } 
}