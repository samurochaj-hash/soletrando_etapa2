# Modelo de compilação para ferramenta Psy-Q/libPS compatível.
PSXSDK ?= /opt/psyq
CC = $(PSXSDK)/bin/ccpsx
CFLAGS = -O2 -I$(PSXSDK)/include -Isrc
all:
	$(CC) $(CFLAGS) -c src/word_bank.c -o word_bank.o
	$(CC) $(CFLAGS) -c src/game_round.c -o game_round.o
clean:
	rm -f word_bank.o game_round.o
