/* Exemplo mínimo de uso do banco de palavras. */
#include "word_bank.h"

int Example_CheckRound(int round_index, const char *player_answer) {
    const WordEntry *entry = WordBank_Get(round_index);
    if (!entry) return 0;
    return WordBank_CheckAnswer(round_index, player_answer);
}
