# Modelo de Makefile. Ajuste conforme a instalação do Psy-Q/libPS.
PSXSDK ?= /opt/psyq
CC = $(PSXSDK)/bin/ccpsx
CFLAGS = -O2 -I$(PSXSDK)/include
LDFLAGS = -L$(PSXSDK)/lib
OBJS = src/main.o src/scene.o src/input.o

all: SOLETRANDO.EXE

SOLETRANDO.EXE: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS) -lgpu -letc -lapi

clean:
	rm -f $(OBJS) SOLETRANDO.EXE
