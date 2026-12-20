#ifndef QUIZ_H
#define QUIZ_H
#include <stddef.h>
typedef struct {const char *palavra, *dica, *regra;} Palavra;
extern const Palavra palavras[];
extern const size_t total_palavras;
int resposta_correta(size_t indice, const char *resposta);
#endif
