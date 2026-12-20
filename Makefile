# Modelo de Makefile Psy-Q/libPS; adapte ao SDK instalado.
PSXSDK ?= /opt/psyq
CC = $(PSXSDK)/bin/ccpsx
CFLAGS = -O2 -I$(PSXSDK)/include
LDFLAGS = -L$(PSXSDK)/lib

all: SOLETRANDO15.EXE

SOLETRANDO15.EXE: src/main.c
	$(CC) $(CFLAGS) -o $@ src/main.c $(LDFLAGS) -lgpu -letc -lapi

clean:
	rm -f SOLETRANDO15.EXE
