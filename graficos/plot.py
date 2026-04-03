#   ================================
#   Felipe Rovigatti Delfino
#   Lucas de Souza Silva
#   Mateus Carrinho Joaquim
#   ================================

import matplotlib.pyplot as plt
import csv
import sys

def plotar_grafico(csv_file):
    iteracoes = []
    atual = []
    melhor = []

    with open(csv_file, 'r') as f:
        reader = csv.DictReader(f)
        for row in reader:
            iteracoes.append(int(row['iteracao']))
            atual.append(float(row['atual']))
            melhor.append(float(row['melhor']))
    
    plt.figure()
    plt.plot(iteracoes, atual, label='Solução Atual', color='blue')
    plt.plot(iteracoes, melhor, label='Melhor Solução', color='red')
    plt.xlabel('Iterações')
    plt.ylabel('Valor da Função Objetivo')
    plt.title(csv_file)
    plt.legend()
    plt.grid()

    nome_saida = csv_file.replace('.csv', '.png')
    plt.savefig(nome_saida)
    plt.close()

if __name__ == "__main__":
    plotar_grafico(sys.argv[1])