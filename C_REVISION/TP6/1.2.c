#include <stdio.h>
#include <stdlib.h> 
#include <stdbool.h>

/**
* PRE : n : n > 0
* POST : la fonction recupere un nombre > 1 et verifie grace a une boucle
* que pour chaque nombre entier plus petit que lui il n'existe pas d'autre 
* nombre qui le devise
* RES : true si n est un nombre entier , false sinon
*/
bool isPrime (int n){

    if(n <= 1){
        return false;
    }
    for(int  i = 2; i < n; i++){
        if(n % i == 0){
            return false;
        }
    }
    return true;
}

/**
* PRE : n >= 2
* POST : sz est egal a la taille (physique et logique)
* du tableau renvoyé
* RES : un tableau trié contenant tous les nombres premiers plus petits 
* que n si aucune erreur n'est survenue ; NULL si une erreur est survenue
*/
int* prime_numbers(int n , int* sz){
    
    int count = 0;
    for(int k = 2; k < n; k++){
        if(isPrime(k)){
            count++;
        }
    }
    *sz = count;

    if(n <= 1){
        return NULL;
    }

    int* tab = (int *) malloc ((*sz) * sizeof(int));

    if(tab == NULL){
        return NULL;
    }
 
    int index = 0;
    for(int k = 2; k < n; k++){
        if(isPrime(k)){
            // == comparaison et = affectation
            tab[index] = k;
            index++;
        }
    }
    
    return tab;

}

int main() {

    int nombre;
    int taille;

    printf("Entrez un nombre entier > 1 :\n");
    scanf("%d" , &nombre);

    int* tableau = prime_numbers(nombre, &taille);
    
    for(int i = 0; i < taille; i++){
        printf("%d\n" , tableau[i]);
    }
}