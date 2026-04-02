#  ================================
#  Felipe Rovigatti Delfino
#  Lucas de Souza Silva
#  Mateus Carrinho Joaquim
#  ================================

CC = gcc
LDFLAGS = -lm

# Arquivos fonte
SRC = main.c \
	  menu/menu.c \
	  funcoes/funcoes.c \
	  recozimento/rs.c \
	  feixes/blf.c \
	  utils/aleatorio.c \
	  utils/inicializa.c \
	  utils/limites.c \
	  utils/vetor.c \
	  utils/vizinho.c
	
# Executável
TARGET = atv3.exe

all:
	$(CC) $(SRC) -o $(TARGET) $(LDFLAGS)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)