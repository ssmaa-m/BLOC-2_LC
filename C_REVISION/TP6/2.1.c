#include <stdio.h> // pour printf et scan
#include <stdlib.h> // pour malloc et realloc
#include <string.h> // pour strcopy etc
#include <ctype.h> // pour toupper
#include <strings.h> // pour strcasecmp
#include <stdbool.h> 

#define TAILLE 29

/*
* PRE : t : tableau de n chaine de caracteres < 0.
* POST : Les n chaines de caractere de t sont affichées sur stdout dans l'ordre
* des indices a raison d'une chaine par ligne , precedée du numero de ligne 
*/
void impTable(char** t , int n){
    for(int i = 1; i < n; i++){
        printf("%d : %s\n" , i , t[i]);
    }
}

// JAMAIS D'EXIT DANS LES FONCTION !!!!

/*
* PRE : chaines : tableau de chaines de caracteres de taille n ne contenant
* pas de chaines nulles
* RES : renvoie vrai si mot se trouve dans le tableau chaines : faux sinon.
*/
bool rechercher(char** chaines, int n , char* mot){
    int present = 0;

        for(int i = 1; i < n; i++){
            // compare sans calcule la case
            if(strcasecmp(chaines[i], mot) == 0){
                present = 1;
            }
        }

        if(present == 1){
            return true;
        }else{
            return false;
        }
}

/*
* PRE : inv : chaines de caracteres , s : tableau de char de taille sz
* POST : La fonction a affiché le message d’invitation inv sur stdout, ensuite elle a lu 
* sur stdin une chaîne de caractère d’au plus sz – 1 caractères, a vérifié qu’elle n’est 
* ni vide, ni trop longue et répété l’opération tant qu’une chaîne valide n’est pas 
* introduite, puis elle a remplacé le ‘\n’ par ‘\0’. La chaîne valide a été placée dans s.
* RES :  renvoie le nombre de caractères de la dernière chaîne lue ; -1 si fin de fichier 
* [Ctrl-D] atteinte
*/
int litEtValideChaine(char* inv , char* s, int sz){

   
    while(1){

         printf("%s" , inv);

        // fin du fichier
        if(fgets(s , sz , stdin) == NULL){
            return -1;
        }

        if(strlen(s) == 1){
            continue;
        }

        if(s[strlen(s) - 1] != '\n'){
            printf("MOT TROP LONG , Veuillez rentrez un nouveau mot :\n");

            int c;
            while((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }

        s[strcspn(s , "\n")] = '\0';

        printf("Nombre de caractere lue : %ld\n" , strlen(s));
        return strlen(s);

    }

}

int main(int argc , char *argv[]){

    int nb_fois_pas_present = 0;

    impTable(argv , argc);

    char mot[TAILLE];
    char inv[] =  "ENTREZ UN MOT :";

    while(1){

        int resultat = litEtValideChaine(inv , mot , TAILLE);


        if(resultat == -1){
            break;
        }

        bool result = rechercher(argv,argc, mot);

        if(result){
            printf("Mot present\n");
        }else{
            printf("Mot absent\n");
            nb_fois_pas_present++;
        }
    }

    printf("Nombre fois qu'un mot lu n'a pas ete trouve dans argv : %d\n" , nb_fois_pas_present);
}