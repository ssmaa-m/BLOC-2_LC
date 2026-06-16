#include <stdio.h>
#include <stdlib.h>


int main(){

    int n;

do{ 
    printf("Entrez un nombre de donner a encoder :");
    scanf("%d" , &n);

    if(n <= 0){
        break;
    }

    int* tab = (int*) malloc(n * sizeof(int));

    
    if(tab == NULL){
        printf("Erreur d'allocation memoire. \n");
        return 1;
    }


    printf("Entrez les donnees : ");
    // p pointe vers &tab[0]
    int* p = tab;

    for (int i = 0; i < n; i++, p++) {
        scanf("%d", p);
    }

    int cptPos = 0;
    int cptNeg = 0;

    for (int* p = tab; p < tab + n; p++) {
        if(*p >= 0){
            cptPos++;
        }else{
            cptNeg++;
        }
    } 

    int* tabPos = (int*) malloc(cptPos * sizeof(int));
    int* tabNeg = (int*) malloc(cptNeg * sizeof(int));

    if(tabPos == NULL || tabNeg == NULL){
        printf("Erreur d'allocation mémoire.\n");
        free(tab);
        return 1;
    }

    int* pos = tabPos;
    int* neg = tabNeg;

    for(int* p = tab; p < tab + n; p++){
        if(*p >= 0){
            *pos++ = *p;
        }else{
            *neg++ = *p;
        }
    }

    printf("Resultat :\n");

    if(cptPos > 0){
        printf("Tableau de valeur positives :");
        for(pos = tabPos; pos < tabPos + cptPos; pos++){
               printf("%d " , *pos);
        }
        printf("\n");
    }else{
        printf("Aucune valeur positive.\n");
    }
    

    if(cptNeg > 0){
        printf("Tableau de valeur negatives :");
        for(neg = tabNeg; neg < tabNeg + cptNeg; neg++){
            printf("%d " , *neg);
        }

        printf("\n");

    }else{
        printf("Aucune valeur negative\n");
    }

    free(tab);
    free(tabPos);
    free(tabNeg);
   
} while(n > 0);   
    printf("Fin du programme. \n");
    return 0;
}