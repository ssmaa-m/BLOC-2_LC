#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h> 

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

      if(n <= 1){
        return NULL;
    }
    
    
    int count = 0;
    for(int k = 2; k < n; k++){
        if(isPrime(k)){
            count++;
        }
    }
    *sz = count;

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

/**
* PRE : t : tableau de longueur sz
* POST :  t représente un tableau trié contenant les sz premiers nombres premiers.
* RES : vrai en cas de succès ; faux sinon
*/
bool first_prime_numbers(int* t, int sz){
    int n = 2;
    int szr; 
    int* pn = prime_numbers(n , &szr);

    if(pn == NULL){
        return false;
    }

    while(szr < sz){
        n = n * 2;
        // &szr renvoie l'adresse de szr et modifie pour renvoyer *sz = count
        pn = prime_numbers(n , &szr);

        if(pn == NULL){
            return false;
        }
    }

    for(int i = 0; i < sz; i++){
        t[i] = pn[i];
    }

    free(pn);
    return true;

}

int main(){

    int t[100];

    if(first_prime_numbers(t , 100)){
        for(int i = 0; i < 100; i++){
            printf("%d " , t[i]);
        }
    }
}