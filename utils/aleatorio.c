//  ================================
//  Felipe Rovigatti Delfino
//  Lucas de Souza Silva
//  Mateus Carrinho Joaquim
//  ================================

#include <stdlib.h>

#include "aleatorio.h"

//  Gera números aleatórios entre um intervalo contínuo a e b.

double aleatorio(double a, double b) {
    return (a + ((b - a) * ((double)rand() / RAND_MAX)));
}