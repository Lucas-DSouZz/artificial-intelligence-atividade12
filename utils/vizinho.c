//  ================================
//  Felipe Rovigatti Delfino
//  Lucas de Souza Silva
//  Mateus Carrinho Joaquim
//  ================================

#include "aleatorio.h"
#include "vizinho.h"

//  Gera um vizinho de x adicionando um valor aleatório.

void vizinho (double *x, double *x_novo, int n, double passo) {
    for (int i = 0; i < n; i++) {
        x_novo[i] = x[i] + aleatorio(-passo, passo);
    }
}