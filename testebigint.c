/* Lucca Carone Marinho de Azevedo 2410295 3WA */
/* não há segundo aluno*/

#include <stdio.h>
#include "bigint.h"

//funções auxiliares para teste
void teste (BigInt res);

void testa_big_val (int numero);

void testa_big_comp2 (int numero);

void testa_big_sum (int numero1, int numero2);

void testa_big_sub (int numero1, int numero2);

void testa_big_mul (int numero1, int numero2);

void testa_big_shl (int numero, int shift);

void testa_big_shr (int numero, int shift);

void testa_big_sar (int numero, int shift);

int main() {

    // testa_big_val(numero);
    printf("======= teste big_val =======\n");
    testa_big_val(0);           // valor nulo
    testa_big_val(128);         // valor positivo
    testa_big_val(-128);        // valor negativo

    // testa_big_comp2(numero);
    printf("======= teste big_comp2 =======\n");
    testa_big_comp2 (0);        // valor nulo
    testa_big_comp2 (128);      // valor positivo
    testa_big_comp2 (-128);     // valor negativo

    // testa_big_sum(numero1, numero2);
    printf("======= teste big_sum =======\n");
    testa_big_sum(256, 0);      // positivo mais nulo
    testa_big_sum(256, 256);    // positivo mais positivo
    testa_big_sum(256, -256);   // positivo mais negativo
    testa_big_sum(-256, -256);  // negativo mais negativo

    // testa_big_sub(numero1, numero2);
    printf("======= teste big_sub =======\n");
    testa_big_sub (53, 0);      // um valor menos valor nulo
    testa_big_sub (0, 53);      // nulo menos valor positivo
    testa_big_sub (0, -53);     // nulo menos valor negativo
    testa_big_sub (53, 53);     // um valor menos ele mesmo
    testa_big_sub (53, 102);    // um valor menos um valor maior
    testa_big_sub (53, 7);      // um valor menos um valor menor
    testa_big_sub (53, -53);    // positivo menos negativo
    testa_big_sub (-53, -102);  // negativo menos negativo
    testa_big_sub (-53, 102);   // negativo menos positivo

    // testa_big_mul(numero1, numero2);
    printf("======= teste big_mul =======\n");
    testa_big_mul(10, 0);       // multiplicação por nulo
    testa_big_mul(10, 256);     // multiplicação positivo com positivo
    testa_big_mul(10, -16);     // multiplicação positivo com negativo
    testa_big_mul(-10, 64);     // multiplicação negativo com positivo
    testa_big_mul(-10, -8);     // multiplicação negativo com negatico
    
    // testa_big_shl(numero, shift);
    printf("======= teste big_shl =======\n");
    testa_big_shl(0, 1);        //shift de valor valor nulo
    testa_big_shl(64, 1);       //shift de valor positivo por n < 8
    testa_big_shl(64, 17);      //shift de valor positivo por n > 8
    testa_big_shl(-64, 1);      //shift de valor negativo por n < 8
    testa_big_shl(-64, 17);     //shift de valor negativo por n > 8
    

    // testa_big_shr(numero, shift);
    printf("======= teste big_shr =======\n");
    testa_big_shr(0, 1);        //shift de valor valor nulo
    testa_big_shr(10000000, 1);       //shift de valor positivo por n < 8
    testa_big_shr(10000000, 17);      //shift de valor positivo por n > 8
    testa_big_shr(-10000000, 1);      //shift de valor negativo por n < 8
    testa_big_shr(-10000000, 17);     //shift de valor negativo por n > 8

    // testa_big_sar(numero, shift);
    printf("======= teste big_sar =======\n");
    testa_big_sar(0, 1);        //shift de valor valor nulo
    testa_big_sar(10000000, 1);       //shift de valor positivo por n < 8
    testa_big_sar(10000000, 17);      //shift de valor positivo por n > 8
    testa_big_sar(-10000000, 1);      //shift de valor negativo por n < 8
    testa_big_sar(-10000000, 17);     //shift de valor negativo por n > 8

    return 0;
}



//funções auxiliares para teste
void teste (BigInt res) {
    for (int i = 15; i >= 0; i--) {
        printf("%02X ", res[i]);
    }
    printf("\n");
}

void testa_big_val (int numero){
    BigInt res;
    big_val(res, numero);
    printf("big_val %d --> ", numero);
    teste(res);
}

void testa_big_comp2 (int numero){
    BigInt a, res;
    big_val(a, numero);
    big_comp2(res, a);
    printf("-(%d) --> ", numero);
    teste(res);
}

void testa_big_sum (int numero1, int numero2){
    BigInt a, b, res;
    big_val(a, numero1);
    big_val(b, numero2);
    big_sum(res, a, b);
    printf("%d + %d --> ", numero1, numero2);
    teste(res);
}

void testa_big_sub (int numero1, int numero2){
    BigInt a, b, res;
    big_val(a, numero1);
    big_val(b, numero2);
    big_sub(res, a, b);
    printf("%d - %d --> ", numero1, numero2);
    teste(res);
}

void testa_big_mul (int numero1, int numero2){
    BigInt a, b, res;
    big_val(a, numero1);
    big_val(b, numero2);
    big_mul(res, a, b);
    printf("%d * %d --> ", numero1, numero2);
    teste(res);
}

void testa_big_shl (int numero, int shift){
    BigInt a, res;
    big_val(a, numero);
    big_shl(res, a, shift);
    printf("%d << %d --> ", numero, shift);
    teste(res);
}

void testa_big_shr (int numero, int shift){
    BigInt a, res;
    big_val(a, numero);
    big_shr(res, a, shift);
    printf("%d >> %d lógico --> ", numero, shift);
    teste(res);
}

void testa_big_sar (int numero, int shift){
    BigInt a, res;
    big_val(a, numero);
    big_sar(res, a, shift);
    printf("%d >> %d aritimético --> ", numero, shift);
    teste(res);
}


//para compilar: gcc -Wall -o testebigint bigint.c testebigint.c 
//para rodar: ./testebigint