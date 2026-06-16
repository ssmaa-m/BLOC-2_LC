#include <stdio.h>
#include <limits.h>

int main() {
    int c;

    printf("Entrez des chiffres (0-9), Ctrl+D pour terminer :\n");

    while((c = getchar()) != EOF) {
        
        printf("caractere lu '%c' - code ascii %d\n", c, c);

        if(c == '\n'){
            continue;
        }

        if(c < '0' || c > '9'){
            printf("Erreur : '%c' n'est pas un chiffre.\n" , c);
         
            while(c != '\n' && c != EOF){
                c = getchar();
            }
            continue;
        }

        int n = c - '0';
        printf("Vous avez saisi le chiffre %d\n" , n);

        int fact = 1;
        for (int i = 1; i <= n; i++) {
            fact = fact * i;
        }

        printf("%d! = %d\n", n, fact);

        int next;
        while((next = getchar()) != '\n' && next != EOF){
             printf("Erreur : veuillez entrer un seul chiffre par ligne.\n");
        }

    }
}
