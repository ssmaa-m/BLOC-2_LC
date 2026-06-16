#include <stdio.h>

int main(void) {
    char c;

    // Lettres majuscules A à Z
    for (c = 'A'; c <= 'Z'; c++) {
        printf("Caractere = '%c' code dec. = %d code hexa. = %X\n", c, c, c);
    }

    // Chiffres 0 à 9
    for (c = '0'; c <= '9'; c++) {
        printf("Caractere = '%c' code dec. = %d code hexa. = %X\n", c, c, c);
    }

    return 0;
}
