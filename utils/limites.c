//  ================================
//  Felipe Rovigatti Delfino
//  Lucas de Souza Silva
//  Mateus Carrinho Joaquim
//  ================================

#include "limites.h"

//  Limita os valores do vetor para melhor funcionamento das funções.

void limites(double *x, int n, double max, double min) {
    for (int i = 0; i < n; i++) {
        if (x[i] > max) x[i] = max;
        else if (x[i] < min) x[i] = min;
    }
}