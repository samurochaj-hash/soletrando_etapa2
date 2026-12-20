#ifndef SOLETRANDO_WORD_BANK_H
#define SOLETRANDO_WORD_BANK_H

typedef struct {
    const char *answer;
    const char *previous_form;
    const char *hint;
    const char *rule;
    int difficulty;
} WordEntry;

int WordBank_Count(void);
const WordEntry *WordBank_Get(int index);
int WordBank_CheckAnswer(int index, const char *typed);

#endif
