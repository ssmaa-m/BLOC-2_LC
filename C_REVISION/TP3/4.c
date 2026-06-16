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

    int *ptr = tableau;

    if(tableau == NULL){
        printf("Erreur allocation\n");
        exit(1);
    }

    printf("Entrez les donnees :\n");

    for(int i = 0 ; i < n; i++){
        // ecrit dans le tableau [0] et avance a chaque fois
        scanf("%d" , ptr);
        ptr++;
    }

    int taillePositif = 0;
    int tailleNegatif = 0;
    ptr = tableau;

    for(int i = 0; i < n; i++){
        if(*ptr >= 0){
            taillePositif++;
        }else{
            tailleNegatif++;
        }
        ptr++;
    }

    int* tableauPositif = (int*) malloc(taillePositif * sizeof(int));
    int* tableauNegatif = (int*) malloc(tailleNegatif * sizeof(int));

    int* ptrPositif = tableauPositif;
    int* ptrNegatif = tableauNegatif;

    if(tableauPositif == NULL){
        printf("Erreur allocation");
        exit(1);
    }

    if(tableauNegatif == NULL){
        printf("Erreur allocation");
        exit(1);
    }

    ptr = tableau;

    printf("Résultats :\n");
    int indexPositif = 0;
    int indexNegatif = 0;
    for(int i = 0; i < n; i++){
        if(*ptr >= 0){
            *ptrPositif = *ptr;
            indexPositif++;
            ptrPositif++;
        }else{
            *ptrNegatif = *ptr;
            indexNegatif++;
            ptrNegatif++;
        }

        ptr++;
    }


    ptrPositif = tableauPositif;
    ptrNegatif = tableauNegatif;
    
    printf("tableau de valeurs positives :");
    for(int i = 0; i < taillePositif; i++){
        printf("%d " , *ptrPositif);
        ptrPositif++;
    }

    printf("\n");

    printf("tableau de valeurs negatives :");
    for(int i = 0; i < tailleNegatif; i++){
        printf("%d " , *ptrNegatif);
        ptrNegatif++;
    }

    printf("\n");

    free(tableau);
    free(tableauPositif);
    free(tableauNegatif);

    }
   
}