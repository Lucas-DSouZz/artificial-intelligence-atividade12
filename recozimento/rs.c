//  ================================
//  Felipe Rovigatti Delfino
//  Lucas de Souza Silva
//  Mateus Carrinho Joaquim
//  ================================

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#include "rs.h"
#include "../utils/aleatorio.h"
#include "../utils/inicializa.h"
#include "../utils/limites.h"
#include "../utils/vetor.h"
#include "../utils/vizinho.h"

#define BETA_MAX 100.0
#define BETA_PASSO 1.01
#define T_INC 50
#define I_MAX 200000

void recozimento_simulado(Funcao f, const char *nome, int n, double max, double min) {
    double x[n], x_novo[n], melhor[n];

    //  Arquivo para salvas os resultados a cada iteração.
    FILE *arquivo;
    char nome_arquivo[200];

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    sprintf(nome_arquivo, "graficos/csv/Recozimento_%s_%02d-%02d-%02d.csv", 
            nome, tm.tm_hour, tm.tm_min, tm.tm_sec);

    arquivo = fopen(nome_arquivo, "w");
    if (arquivo == NULL) {
        printf("Erro ao criar o arquivo de resultados.\n");
        return;
    }

    fprintf(arquivo, "iteracao,atual,melhor\n");
    //  .

    //  Inicialização dos vetores e parâmetros.
    solucao_aleatoria(x, n, max, min);
    copia_vetor(melhor, x, n);

    double beta = 0.001;
    double passo = (max - min) * 0.1;
    int i = 0;
    //  .

    //  Recozimento simulado.
    while ((beta < BETA_MAX) && (i < I_MAX)) {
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

        fprintf(arquivo, "%d,%f,%f\n", i, fx, f(melhor, n));  // Salva a iteração, a solução atual e a melhor solução.

        i++;

        //  Atualiza o parâmetro beta.
        if (i % T_INC == 0) {
            beta *= BETA_PASSO;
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
    printf("Resultados salvos em: %s\n", nome_arquivo);
    //  .

    fclose(arquivo);
}