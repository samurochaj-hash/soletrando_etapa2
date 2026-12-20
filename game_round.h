#ifndef SOLETRANDO_GAME_ROUND_H
#define SOLETRANDO_GAME_ROUND_H

#include "word_bank.h"

#define ROUND_MAX_WORDS 20
#define ROUND_FEEDBACK_NONE 0
#define ROUND_FEEDBACK_CORRECT 1
#define ROUND_FEEDBACK_WRONG 2

typedef struct {
    int order[ROUND_MAX_WORDS];
    int count;
    int position;
    int score;
    int streak;
    int feedback;
    int answered;
} RoundState;

void Round_Start(RoundState *state, int difficulty, unsigned int seed);
const WordEntry *Round_Current(const RoundState *state);
int Round_Submit(RoundState *state, const char *answer);
void Round_Next(RoundState *state);
const char *Round_Feedback(const RoundState *state);
const char *Round_Explanation(const RoundState *state);
int Round_IsFinished(const RoundState *state);

#endif
