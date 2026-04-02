//  ================================
//  Felipe Rovigatti Delfino
//  Lucas de Souza Silva
//  Mateus Carrinho Joaquim
//  ================================

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "funcoes.h"

//  Implementação das funções que podem ser utilizadas nos algoritmos de otimização.
//  Implementadas com auxílio de LLM.

double rastrigin(double *x, int n) {
    double soma = 10.0 * n;

    for (int i = 0; i < n; i++) {
        soma += (x[i] * x[i]) - (10.0 * cos(2 * M_PI * x[i]));
    }

    return soma;
}

double rosenbrock(double *x, int n) {
    double soma = 0.0;

    for (int i = 0; i < n - 1; i++) {
        double a = x[i + 1] - (x[i] * x[i]);
        double b = 1 - x[i];
        soma += (100 * (a * a)) + (b * b);
    }

    return soma;
}

double griewank(double *x, int n) {
    double soma = 0.0;
    double produto = 1.0;

    for (int i = 0; i < n; i++) {
        soma += (x[i] * x[i]) / 4000.0;
        produto *= cos(x[i] / sqrt(i + 1));
    }

    return (soma - produto + 1.0);
}