#include <stdio.h>
#include <stdlib.h>

int main() {

    int n;
    printf("ENTREZ UN NOMBRE ENTIER (n > 1) :\n ");
    scanf("%d" , &n);

    if(n < 1){
        exit(1);
    }

    for(int i = 1; i <= n ; i++){
        if(n % i == 0){
            printf("%d\n" , i);
        }
    }
}