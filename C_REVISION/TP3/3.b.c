#include <stdio.h>
#include <stdlib.h>

int main () {
    
    while(1){

    int n;
    printf("Entrez le nombre de donnees : ");
    scanf("%d" , &n);

    if(n <= 0){
        break;
    }

    int* tableau = (int*) malloc(n * sizeof(int));

    if(tableau == NULL){
        printf("Erreur allocation\n");
        exit(1);
    }

    printf("Entrez les donnees :\n");

    int val;
    for(int i = 0 ; i < n; i++){
        scanf("%d" , &val);
        tableau[i] = val;
    }

    int taillePositif = 0;
    int tailleNegatif = 0;

    for(int i = 0; i < n; i++){
        if(tableau[i] >= 0){
            taillePositif++;
        }else{
            tailleNegatif++;
        }
    }

    int* tableauPositif = (int*) malloc(taillePositif * sizeof(int));
    int* tableauNegatif = (int*) malloc(tailleNegatif * sizeof(int));

    if(tableauPositif == NULL){
        printf("Erreur allocation");
        exit(1);
    }

    if(tableauNegatif == NULL){
        printf("Erreur allocation");
        exit(1);
    }

    printf("Résultats :\n");
    int indexPositif = 0;
    int indexNegatif = 0;
    for(int i = 0; i < n; i++){
        if(tableau[i] >= 0){
            tableauPositif[indexPositif] = tableau[i];
            indexPositif++;
        }else{
            tableauNegatif[indexNegatif] = tableau[i];
            indexNegatif++;
        }
    }

    printf("tableau de valeurs positives :");
    for(int i = 0; i < taillePositif; i++){
        printf("%d " , tableauPositif[i]);
    }

    printf("\n");

    printf("tableau de valeurs negatives :");
    for(int i = 0; i < tailleNegatif; i++){
        printf("%d " , tableauNegatif[i]);
    }

    printf("\n");

    free(tableau);
    free(tableauPositif);
    free(tableauNegatif);

    }
   
}