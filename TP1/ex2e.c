#include <stdio.h>

int main(){
    int a;
    int b;

    do {
        printf("Entrez deux nombre entier strictement positifs :");
        scanf("%d%d", &a, &b);
    }while(a <= 0 || b <= 0);

    if(b > a){
        int tmp = a;
        a = b;
        b = tmp;
    }

    int quotient = 0;
    int somme = 0;

    while( somme + b <= a){
        somme += b;
        quotient++;
    }

    printf("%d / %d = %d ; reste = %d\n", a, b, quotient, a-somme);
}