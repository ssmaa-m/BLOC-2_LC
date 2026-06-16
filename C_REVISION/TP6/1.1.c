#include <stdio.h>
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

int main (){
    int nombre;
    printf("Entrez un nombre :\n");
    scanf("%d", &nombre);

    bool resultat = isPrime(nombre);

    if(resultat == true){
        printf("Le nombre %d est un nombre premier\n" , nombre);
    }else{
        printf("Le nombre %d n'est pas un nombre premier\n" , nombre);
    }
}