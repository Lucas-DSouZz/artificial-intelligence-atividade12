//  ================================
//  Felipe Rovigatti Delfino
//  Lucas de Souza Silva
//  Mateus Carrinho Joaquim
//  ================================

#ifndef FUNCOES_H
#define FUNCOES_H

typedef double (*Funcao)(double*, int);

double rastrigin(double *x, int n);
double rosenbrock(double *x, int n);
double griewank(double *x, int n);

#endif