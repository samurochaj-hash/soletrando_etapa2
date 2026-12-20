#include "quiz.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
 assert(total_palavras==16);
 assert(resposta_correta(0,"ideia"));
 assert(!resposta_correta(0,"idéia"));
 assert(resposta_correta(7,"pôde"));
 assert(!resposta_correta(7,"pode"));
 assert(!resposta_correta(total_palavras,""));
 assert(!resposta_correta(0,NULL));
 puts("Testes do nucleo de ortografia: OK"); return 0;
}
