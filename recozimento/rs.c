//  ================================
//  Felipe Rovigatti Delfino
//  Lucas de Souza Silva
//  Mateus Carrinho Joaquim
//  ================================

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "rs.h"
#include "../utils/aleatorio.h"
#include "../utils/inicializa.h"
#include "../utils/limites.h"
#include "../utils/vetor.h"
#include "../utils/vizinho.h"

void recozimento_simulado(Funcao f, int n, double max, double min) {
    double x[n], x_novo[n], melhor[n];

    //  Inicialização dos vetores e parâmetros.
    solucao_aleatoria(x, n, max, min);
    copia_vetor(melhor, x, n);

    double beta = 0.001;
    double beta_max = 100.0;
    double beta_passo = 1.025;

    int t_inc = 100;
    int i = 0;
    int i_max = 100000;

    double passo = (max - min) * 0.05;
    //  .

    //  Recozimento simulado.
    while ((beta < beta_max) && (i < i_max)) {
        //  Gera um vizinho.
        vizinho(x, x_novo, n, passo);
        limites(x_novo, n, max, min);

        //  Calcula a função objetivo para a solução atual e para o vizinho.
        double fx = f(x, n);
        double fx_novo = f(x_novo, n);
        
        //  Probabilidade de aceitação.
        double probabilidade = exp(beta * (fx - fx_novo));
        if (probabilidade > 1.0) probabilidade = 1.0;

        //  Aceita ou não o vizinho com base na probabilidade.
        if (aleatorio(0, 1) < probabilidade) {
            copia_vetor(x, x_novo, n);
            fx = fx_novo;
        }

        //  Atualiza a melhor solução global encontrada.
        if (fx < f(melhor, n)) {
            copia_vetor(melhor, x, n);
        }

        i++;

        //  Atualiza o parâmetro beta.
        if (i % t_inc == 0) {
            beta *= beta_passo;
        }

        //  Passo diminui aos poucos, com limite.
        passo *= 0.999; 
        if (passo < 1e-6) passo = 1e-6;
    }

    //  Imprime a melhor solução encontrada.
    printf("Melhor solucao encontrada:\n\n");

    printf("Vetor solucao:\n");
    for (i = 0; i < n; i++) {
        printf("x[%d] = %f\n", i, melhor[i]);
    }

    printf("\nSolucao: f(x) = %f\n", f(melhor, n));
    //  .
}