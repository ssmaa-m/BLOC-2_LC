#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <stdbool.h>

#define TAILLE 29

int main (int argc , char* argv[]) {

    for(int i = 1; i < argc; i++){
        printf("%d) %s\n" , i ,argv[i]);
    }

    char ligne[TAILLE];
    int nb_mots_pas_lu = 0;
    while(fgets(ligne , TAILLE , stdin) != NULL){

        int taille = strlen(ligne) - 1;

        if(ligne[taille] != '\n'){
            printf("Le mot est trop long , Recommencez !\n");

            int c;
            while((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        // si le mot n'est pas trop long il faut remplacer le \n avec \0
        ligne[taille] = '\0';

        printf("La chaine lue est : %s\n", ligne);
        printf("Longeurs du mot lu : %d\n" , taille);

        bool present = false;
        for(int i = 1; i < argc; i++){
            if(strcasecmp(argv[i],ligne) == 0){
                present = true;
                break;
            }
        }

        if(!present){
            printf("Absent\n");
            nb_mots_pas_lu++;
        }else{
            printf("Present\n");
        }

        printf("Nombre de fois que le mot lu n'a pas été trouvé : %d\n" , nb_mots_pas_lu);
    }

}