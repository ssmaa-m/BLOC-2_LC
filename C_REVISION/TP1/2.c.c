#include <stdio.h>
#include <stdlib.h>

int main(){

    for(int  i = 'A' ; i <= 'Z'; i++){
        printf("Caractère = %c  code dec. = %d code hexa. = %x\n" , i , i ,i );
    }

    printf("\n");

    for(int i = '1' ; i <= '9'; i++){
        printf("Caractère = %c  code dec. = %d code hexa. = %x\n" , i , i , i);
    }

}