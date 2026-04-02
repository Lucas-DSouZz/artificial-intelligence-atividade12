//  ================================
//  Felipe Rovigatti Delfino
//  Lucas de Souza Silva
//  Mateus Carrinho Joaquim
//  ================================

#include "vetor.h"

//  Funções auxiliares para manipulação de vetores.

void copia_vetor(double *destino, double *origem, int n) {
    for (int i = 0; i < n; i++) {
        destino[i] = origem[i];
    }
}