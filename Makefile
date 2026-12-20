# Acrescente word_bank.c aos objetos do projeto PS1.
# Exemplo genérico; ajuste ao SDK/compilador instalado.
PSXSDK ?= /opt/psyq
CC = $(PSXSDK)/bin/ccpsx
CFLAGS = -O2 -I$(PSXSDK)/include -Isrc

all:
	$(CC) $(CFLAGS) -c src/word_bank.c -o word_bank.o

clean:
	rm -f word_bank.o
