#ifndef UI_ROUND_H
#define UI_ROUND_H

#include "game_round.h"

typedef enum {
    UI_SCREEN_MENU = 0,
    UI_SCREEN_PLAYING,
    UI_SCREEN_FEEDBACK,
    UI_SCREEN_FINISHED
} UiScreen;

typedef struct {
    UiScreen screen;
    RoundState round;
    unsigned int seed;
    char typed_answer[64];
    unsigned int total_rounds;
    unsigned int rounds_played;
    unsigned int score;
    unsigned int correct_count;
    unsigned int incorrect_count;
    unsigned int difficulty;
    int last_was_correct;
    char feedback[128];
    char explanation[256];
} UiGame;

void UI_Init(UiGame *ui, unsigned int difficulty, unsigned int total_rounds, unsigned int seed);
int UI_Start(UiGame *ui);
int UI_TypeChar(UiGame *ui, char c);
void UI_Backspace(UiGame *ui);
int UI_Submit(UiGame *ui);
int UI_Next(UiGame *ui);
void UI_ReturnToMenu(UiGame *ui);

/* A camada gráfica do PS1 pode chamar estas funções para obter o estado atual. */
const char *UI_CurrentWord(const UiGame *ui);
const char *UI_CurrentHint(const UiGame *ui);
const char *UI_TypedAnswer(const UiGame *ui);

#endif
