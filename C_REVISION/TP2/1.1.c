#include <stdio.h>
#include <stdlib.h>

#define TAILLE 50

int main() {

    double tab[TAILLE];
    double val;

    printf("Entrez les notes des etudiants , Ctrl-D pour terminer :\n");
    int index = 0;
    while(scanf("%lf" , &val) != EOF){
        tab[index] = val;
        index++;
    }

    double somme = 0;
    for(int i = 0; i < index; i++){
        somme = somme + tab[i];
    }
        
    double moyenne = somme / index;

    printf("Moyenne = %.3f\n" , moyenne);
    printf("Ecarts des etudiants par rapport a la moyenne :\n");

    double ecart = 0;
    for(int i = 0; i < index; i++){
        ecart = tab[i] - moyenne;
        printf("Etudiant %d: %.3f - %.3f = %.3f\n" , (i + 1) , tab[i] , moyenne , ecart);
        
    }

}