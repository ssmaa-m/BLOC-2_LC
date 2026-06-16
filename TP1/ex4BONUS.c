#include <stdio.h>

int main() {
    int a;
    int b;

    printf("Entrez un nombre au clavier");
    scanf("%d" , &a);
    printf("Entrez un deuxiemme nombre au clavier :");
    scanf("%d" , &b);

    if(a < 0 || a > 255 || b < 0 || b > 255){
        printf("Erreur : les nombres doivent etre compris entre 0 et 255");
        return 1;
    }

    if(a > b){
        int temp = a;
        a = b;
        b = temp;
    }

    for(int i = a ; i <= b ; i++){
        printf("ASCII '%c' dec %3d hex %2X\n" , i , i , i);
    }
}