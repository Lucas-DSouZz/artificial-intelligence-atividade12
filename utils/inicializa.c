//  ================================
//  Felipe Rovigatti Delfino
//  Lucas de Souza Silva
//  Mateus Carrinho Joaquim
//  ================================

#include "aleatorio.h"
#include "inicializa.h"

//  Gera uma solução aleatória dentro dos limites especificados

void solucao_aleatoria(double *x, int n, double max, double min) {
    for (int i = 0; i < n; i++) {
        x[i] = aleatorio(min, max);
    }
}