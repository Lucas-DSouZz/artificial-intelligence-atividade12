//  ================================
//  Felipe Rovigatti Delfino
//  Lucas de Souza Silva
//  Mateus Carrinho Joaquim
//  ================================

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "blf.h"
#include "../utils/aleatorio.h"
#include "../utils/inicializa.h"
#include "../utils/limites.h"
#include "../utils/vetor.h"
#include "../utils/vizinho.h"

#define M 10
#define T_ULTIMOS 20

void descida_da_colina(Funcao f, double *x, int n, double max, double min, int t_par){ 
    double x_novo[n];
    double passo = (max - min) * 0.05;

    for (int i = 0; i < t_par; i++) {
        //  Gera um vizinho.
        vizinho(x, x_novo, n, passo);
        limites(x_novo, n, max, min);

        //  Calcula a função objetivo para a solução atual e para o vizinho.
        double fx = f(x, n);
        double fx_novo = f(x_novo, n);

        //  Descida da colina estocástica.
        double probabilidade = exp(fx - fx_novo);
        if (probabilidade > 1.0) probabilidade = 1.0;

        if (aleatorio(0, 1) < probabilidade) {
            copia_vetor(x, x_novo, n);
        } 
        //  .

        //  Passo diminui aos poucos, com limite.
        passo *= 0.999; 
        if (passo < 1e-6) passo = 1e-6;
    }
}

//  Calcula a variância dos valores de um vetor.
double variancia(double *v, int n) {
    double media = 0.0;
    double var = 0.0;

    for (int i = 0; i < n; i++) media += v[i];
    media /= n;

    for (int i = 0; i < n; i++) {
        double diferenca = v[i] - media;
        var += (diferenca * diferenca);
    }

    return (var / n);
}

void busca_local_por_feixes(Funcao f, int n, double max, double min) {
    double x[n], melhor[n];
    double historico[T_ULTIMOS];
    int historico_index = 0;

    //  Inicialização dos vetores e parâmetros.
    solucao_aleatoria(x, n, max, min);
    copia_vetor(melhor, x, n);

    int t_max = 1000;
    int t_par = 100;
    double tol = 1e-6;
    //  .

    //  Busca local por feixes.
    for (int t = 0; t < t_max; t++) {
        double candidatos[M][n];
        double valores[M];

        //  Gera M vizinhos.
        for (int i = 0; i < M; i++) {
            vizinho(x, candidatos[i], n, ((max - min) * 0.1));
            limites(candidatos[i], n, max, min);

            //  Refina cada vizinho usando descida da colina estocástiaca.
            descida_da_colina(f, candidatos[i], n, max, min, t_par);
            valores[i] = f(candidatos[i], n);
        }

        //  Seleciona o melhor vizinho.
        int melhor_index = 0;
        for (int i = 1; i < M; i++) {
            if (valores[i] < valores[melhor_index]) {
                melhor_index = i;
            }
        }

        copia_vetor(x, candidatos[melhor_index], n);
        //  .

        //  Atualiza a melhor solução global encontrada.
        if (f(x, n) < f(melhor, n)) {
            copia_vetor(melhor, x, n);
        }

        //  Atualiza o histórico de valores para verificar a convergência.
        historico[historico_index % T_ULTIMOS] = f(x, n);
        historico_index++;

        //  Critério de parada baseado na variância dos últimos valores.
        if (historico_index >= T_ULTIMOS) {
            if (variancia(historico, T_ULTIMOS) < tol) {
                break;
            }
        }
    }

    //  Imprime a melhor solução encontrada.
    printf("Melhor solucao encontrada:\n");

    printf("Vetor solucao:\n");
    for (int i = 0; i < n; i++) {
        printf("x[%d] = %f\n", i, melhor[i]);
    }

    printf("\nSolucao: f(x) = %f\n", f(melhor, n));
    //  .
}