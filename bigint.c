/* Lucca Carone Marinho de Azevedo 2410295 3WA*/
/* não há segundo aluno*/

#include "bigint.h"
#include <stdio.h>

void zera (BigInt res);
void faz_copia (BigInt copia, BigInt original);

/**
 *@brief a função transforma um long em um BigInt
 *@param res onde a resposta será armazenada
 *@param val valor no formato long a ser convertido para BigInt
*/
void big_val (BigInt res, long val){
    zera(res);

    for (int i = 0; i < 8; i++){
        res[i] = (val >> (8*i)) & 0xFF; //transforma val em binário e separa os bits em grupos de 8
    }

    unsigned char sinal = (val < 0) ? 0xFF : 0x00; //verifica se valor era negativo
    for (int i = 8; i < (NUM_BITS/8); i++) res[i] = sinal; //completa os espaços vazios com 0s ou Fs dependendo do sinal
}

/* Operacoes aritmeticas */

/**
 *@brief a função muda o sinal do valor a
 *@param res onde a resposta será armazenada
 *@param val valor no formato BigInt que tera sinal invertido
*/
void big_comp2(BigInt res, BigInt a){
    zera(res);
    for (int i = 0; i < (NUM_BITS/8); i++){
        res[i] = ~a[i]; //inverte byte por byte
    }

    int i = 0;
    res[i]++; //adiciona 1 ao número (necessário ao mudar o sinal de um número)

    //loop para cuidar de possível carry
    while (res[i] == 0x00 && i < 15){
        i++;
        res[i]++;
    }

}

/**
 *@brief a função fará a soma a + b
 *@param res onde a resposta será armazenada
 *@param a valor 1 da soma
 *@param b valor 2 da soma
*/
void big_sum (BigInt res, BigInt a, BigInt b){
    zera(res);
    int carry = 0; //inicia o carry
    int temp; //cria variável temp para armazenar soma dos bytes temporariamente

    for (int i = 0; i < (NUM_BITS/8); i++){
        temp = (a[i] + b[i] + carry); //valor equivalente a soma de a e b no byte atual + o carry
        carry = (temp > 0xFF) ? 1: 0; //se o resultado for maior que 0xFF então ele carrega 1 para a próxima soma
        res[i] = temp & 0xFF; //aloca a resposta da soma do byte atual em res[i]
    }
}

/**
 *@brief a função fará a subtração a - b
 *@param res onde a resposta será armazenada
 *@param a valor que será subtraido
 *@param b valor que subtrairá
*/
void big_sub (BigInt res, BigInt a, BigInt b){
    zera(res);
    BigInt temp_b; //inicia variável temporária que armazenará -b
    
    big_comp2(temp_b, b); //inverte b e armazenaem temp_b
    big_sum(res, a, temp_b); //realiza uma soma porém agora com sinal de b invertido -> a - b = a + (-b)
}

/**
 *@brief a função fará a multiplicação a * b
 *@param res onde a resposta será armazenada
 *@param a valor 1 do produto
 *@param b valor 2 do produto
*/
void big_mul(BigInt res, BigInt a, BigInt b) {
    BigInt a_pos, b_pos, temp_res;
    int sinal_a = 0, sinal_b = 0; //variáveis que vão armazenar o sinal de a e b
    zera(res);
    zera(temp_res);


    // Copia a e b para variáveis temporárias
    for (int i = 0; i < (NUM_BITS/8); i++) {
        a_pos[i] = a[i];
        b_pos[i] = b[i];
    }

    // Detecta sinal de a e b --> se for negativo transforma em positivo e salva esta informação
    if (a[15] & 0x80) {
        sinal_a = 1;
        big_comp2(a_pos, a);
    }

    if (b[15] & 0x80) {
        sinal_b = 1;
        big_comp2(b_pos, b);
    }

    // Multiplicação byte a byte agora com ambos a e b positivos
    for (int i = 0; i < (NUM_BITS/8); i++) {
        for (int j = 0; j < (NUM_BITS/8) - i; j++) {
            unsigned int valor_atual = temp_res[i + j] + a_pos[i] * b_pos[j]; //calcula o valor atual da multiplicação byte a byte 
            temp_res[i + j] = valor_atual & 0xFF; //corta o valor atual para 1 byte
            if (i + j + 1 < (NUM_BITS/8))
                temp_res[i + j + 1] += valor_atual >> 8; //adiciona o carry ao byte seguinte
        }
    }

    // Ajusta o sinal do resultado
    if (sinal_a ^ sinal_b) {
        big_comp2(res, temp_res); //se era pra ser negativo usa big_comp2
    } else{
        faz_copia(res, temp_res); //se era esperado ser positivo apenas copia o valor para res
    }
}


/* Operacoes de deslocamento */

/**
 *@brief a função fará o deslocameno a << n
 *@param res onde a resposta será armazenada
 *@param a valor que será deslocado
 *@param n valor de bits que serão deslocados
*/
void big_shl (BigInt res, BigInt a, int n){
    zera(res);

    int byte_shift = n/8; //para cada 8 bits pulados fica mais simples pular 1 byte
    int bit_shift = n%8; //a sobra da divisão por 8 é a quantidade de bits que vamos pular

    //começando pelo byte mais significativo
    for (int i = 15; i >= byte_shift; i--){
        unsigned char byte_atual = (a[i - byte_shift]); //se n > 7 então temos que ver qual byte se encaixaria no nosso atual
        unsigned char value_after_shift = (byte_atual << bit_shift) & 0xFF; //calcula o valor que não passar para fora do byte
        unsigned char carry = (byte_atual >> (8 -bit_shift)) & 0xFF; //calcula o carry do shift
        res[i] = value_after_shift; //insere o valor que não passa para fora do byte no byte atual
        
        //verifica se o byte imedatamente mais significativo existe
        if (i + 1 < (NUM_BITS/8)){
            res[i+1] |= carry; //adiciona o carry ao byte imediatamente mais significativo
        } 
    }

    for (int i = 0; i < byte_shift; i++){
        res[i] = 0; //zera os bytes menos significativos que não receberam um valor após o shift
    }

}

/**
 *@brief a função fará o deslocameno a >> n lógico (não preservará o sinal)
 *@param res onde a resposta será armazenada
 *@param a valor que será deslocado
 *@param n valor de bits que serão deslocados
*/
void big_shr (BigInt res, BigInt a, int n){
    zera(res);

    int byte_shift = n/8; 
    int bit_shift = n%8;

    for (int i = 0; i < (NUM_BITS/8); i++){
        if (i + byte_shift < (NUM_BITS/8)){
            res[i] = (a[i + byte_shift] >> bit_shift) & 0xFF; //coleta os bits menos significativos do byte depois do shift
        }

        if (i + byte_shift + 1 < (NUM_BITS/8) && bit_shift != 0){
            res[i] |= (a[i + byte_shift + 1] << (8 - bit_shift)) & 0xFF; //coleta os bits mais significativos do byte depois do shift
        }

    }

}

/**
 *@brief a função fará o deslocameno a >> n aritimético (preservará o sinal)
 *@param res onde a resposta será armazenada
 *@param a valor que será deslocado
 *@param n valor de bits que serão deslocados
*/
void big_sar(BigInt res, BigInt a, int n){
    zera(res);
    int sinal = (a[15] >= 128) ? 1 : 0; 
    //se o valor do byte mais significavo for maior que 128 então o número é negativo
    //assim, é importante presesvar esta infomação em um int sinal

    big_shr(res, a, n); //agora basta usar big_shr e adicionar o sinal depois se for negativo

    //adicionamos o sinal correto
    if (sinal){ // se for true o valor é negativo
        int bit_shift = n%8;
        int byte_shift = n/8;

        for (int i = 15; i > 15-byte_shift; i--){
            res[i] = 0xFF; //preenche todos os bytes vazios com 0xFF para que o número se torne negativo
        }        
        
        if (bit_shift != 0)
        res[15 - byte_shift] |= (0xFF << (8 - bit_shift)) & 0xFF; //caso bit_shift seja diferente de zero existe um byte que precisa ser parcialmente preenchido
    }
}

//funções auxiliares

//esta função zera qualquer BigInt
void zera(BigInt res){
    for (int i = 0; i < (NUM_BITS/8); i++){
        res[i] = 0;
    }
}

//esta função copia o valor de um BigInt para outro
void faz_copia (BigInt copia, BigInt original) {
    for (int i = 0; i < (NUM_BITS/8); i++){
        copia[i] = original[i];
    }
}