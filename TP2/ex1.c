#include <stdio.h>
#define SIZE 50

int main(){

    float tab[SIZE];
    int n = 0; // nombre de note
    float somme = 0;

    printf("Entrez les notes des étudiants, Ctrl+D pour terminer:\n");

    float c;
    while(n < SIZE && scanf("%f", &c) != EOF){
        tab[n] = c;
        somme += c;
        n++;
    }

    float moyenne = somme / n;
    printf("Moyenne = %.2f\n" , moyenne);

    printf("Ecarts des étudiants par rapport à la moyenne:\n");
    for(int i = 0; i < n; i++){
        printf("Etudiant %d : %.2f - %lf = %lf" , i + 1, tab[i] , moyenne , tab[i] - moyenne);
    }
}



