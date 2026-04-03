//  ================================
//  Felipe Rovigatti Delfino
//  Lucas de Souza Silva
//  Mateus Carrinho Joaquim
//  ================================

#include <stdio.h>

#include "menu.h"
#include "../feixes/blf.h"
#include "../funcoes/funcoes.h"
#include "../recozimento/rs.h"

#define TRUE 1
#define LINHA printf("================================\n")
#define TRACO printf("--------------------------------\n")

void menu() {
    char *nome;
    int algoritmo;
    int funcao;
    int aux;

    Funcao f = NULL;
    double max, min;
    int n;

    LINHA;
    printf("Atividade 3 - Menu\n");
    LINHA;
    printf("Feito por:\n"
            "   Felipe Rovigatti Delfino\n"
            "   Lucas de Souza Silva\n"
            "   Matheus Carrinho Joaquim\n");

    while (TRUE) {
        LINHA;
        printf("Escolha o algoritmo de otimizacao:\n");
        printf("1 - Recozimento simulado\n");
        printf("2 - Busca local por feixes\n");
        printf("0 - Encerrar\n");
        TRACO;
        
        while (TRUE) {
            printf("> ");
            scanf("%d", &algoritmo);

            if (algoritmo == 0) {
                LINHA;
                printf("Encerrando o programa...\n");
                LINHA;
                return;
            } else if ((algoritmo == 1) || (algoritmo == 2)) {
                LINHA;
                break;
            } else {
                TRACO;
                printf("Opcao invalida. Tente novamente.\n");
                while (getchar() != '\n');  //  Limpa o buffer de entrada.
                TRACO;
            }
        }

        printf("Escolha a funcao a ser otimizada:\n");
        printf("1 - Rastrigin\n");
        printf("2 - Rosenbrock\n");
        printf("3 - Griewank\n");
        TRACO;

        while (TRUE) {
            printf("> ");
            scanf("%d", &funcao);

            if ((funcao != 1) && (funcao != 2) && (funcao != 3)) {
                TRACO;
                printf("Opcao invalida. Tente novamente.\n");
                while (getchar() != '\n');  //  Limpa o buffer de entrada.
                TRACO;
            } else {
                LINHA;
                switch (funcao) {
                    case 1:
                        f = rastrigin;
                        nome = "Rastrigin";
                        max = 5.12; min = -5.12;
                        break;
                    case 2:
                        f = rosenbrock;
                        nome = "Rosenbrock";
                        max = 2.048; min = -2.048;
                        break;
                    case 3:
                        f = griewank;
                        nome = "Griewank";
                        max = 600; min = -600;
                        break;
                    default:
                        printf("ERRO! Isso nao deveria acontecer...\n");
                        continue;
                }

                break;
            }
        }

        printf("Informe a dimensao da funcao:\n");
        TRACO;
        while (TRUE) {
            printf("> ");
            scanf("%d", &n);
            if (n > 0) {
                break;
            } else {
                printf("Dimensao invalida. Tente novamente.\n");
                TRACO;
            }
        }
        LINHA;

        switch (algoritmo) {
            case 1:
                recozimento_simulado(f, nome, n, max, min);
                LINHA;
                while (TRUE) {
                    printf("Pressione '0' para voltar ao menu.\n"
                            "> ");
                    scanf("%d", &aux);
                    if (aux == 0) { 
                        break;
                    } else { 
                        printf(":(\n");
                    }
                }
                break;
            case 2:
                busca_local_por_feixes(f, nome, n, max, min);
                LINHA;
                while (TRUE) {
                    printf("Pressione '0' para voltar ao menu.\n"
                            "> ");
                    scanf("%d", &aux);
                    if (aux == 0) { 
                        break;
                    } else { 
                        printf(":(\n");
                    }
                }
                break;
            default:
                printf("ERRO! Isso nao deveria acontecer...\n");
        }
    }
}