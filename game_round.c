#include "game_round.h"

static unsigned int next_random(unsigned int *seed) {
    *seed = (*seed * 1103515245u + 12345u);
    return (*seed >> 16) & 0x7fffu;
}

void Round_Start(RoundState *state, int difficulty, unsigned int seed) {
    int i, j, n = 0;
    int candidates[ROUND_MAX_WORDS];
    if (!state) return;
    state->count = 0;
    state->position = 0;
    state->score = 0;
    state->streak = 0;
    state->feedback = ROUND_FEEDBACK_NONE;
    state->answered = 0;

    for (i = 0; i < WordBank_Count() && n < ROUND_MAX_WORDS; ++i) {
        const WordEntry *entry = WordBank_Get(i);
        if (entry && (difficulty <= 0 || entry->difficulty == difficulty))
            candidates[n++] = i;
    }

    /* Embaralhamento Fisher-Yates usando gerador simples e determinístico. */
    for (i = n - 1; i > 0; --i) {
        j = (int)(next_random(&seed) % (unsigned int)(i + 1));
        { int tmp = candidates[i]; candidates[i] = candidates[j]; candidates[j] = tmp; }
    }
    for (i = 0; i < n; ++i) state->order[i] = candidates[i];
    state->count = n;
}

const WordEntry *Round_Current(const RoundState *state) {
    if (!state || Round_IsFinished(state)) return 0;
    return WordBank_Get(state->order[state->position]);
}

int Round_Submit(RoundState *state, const char *answer) {
    int correct;
    if (!state || state->answered || Round_IsFinished(state)) return 0;
    correct = WordBank_CheckAnswer(state->order[state->position], answer);
    state->answered = 1;
    if (correct) {
        state->feedback = ROUND_FEEDBACK_CORRECT;
        state->streak++;
        state->score += 100 + ((state->streak > 1) ? (state->streak - 1) * 10 : 0);
    } else {
        state->feedback = ROUND_FEEDBACK_WRONG;
        state->streak = 0;
    }
    return correct;
}

void Round_Next(RoundState *state) {
    if (!state || !state->answered || Round_IsFinished(state)) return;
    state->position++;
    state->answered = 0;
    state->feedback = ROUND_FEEDBACK_NONE;
}

const char *Round_Feedback(const RoundState *state) {
    if (!state || state->feedback == ROUND_FEEDBACK_NONE) return "Aguardando resposta";
    if (state->feedback == ROUND_FEEDBACK_CORRECT) return "Resposta correta!";
    return "Resposta incorreta. Confira a explicacao.";
}

const char *Round_Explanation(const RoundState *state) {
    const WordEntry *entry;
    if (!state || !state->answered) return "";
    entry = WordBank_Get(state->order[state->position]);
    return entry ? entry->rule : "";
}

int Round_IsFinished(const RoundState *state) {
    return !state || state->position >= state->count;
}
