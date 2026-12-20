
#include "ui_round.h"
#include <stdio.h>
#include <string.h>

void UI_Init(UiGame *ui, unsigned int difficulty, unsigned int total_rounds, unsigned int seed) {
    memset(ui, 0, sizeof(*ui));
    ui->screen = UI_SCREEN_MENU;
    ui->difficulty = difficulty;
    ui->total_rounds = total_rounds ? total_rounds : 10;
    ui->seed = seed;
}

int UI_Start(UiGame *ui) {
    if (!ui) return 0;
    ui->score = ui->correct_count = ui->incorrect_count = ui->rounds_played = 0;
    ui->typed_answer[0] = ui->feedback[0] = ui->explanation[0] = '\0';
    Round_Start(&ui->round, (int)ui->difficulty, ui->seed);
    if (Round_IsFinished(&ui->round)) return 0;
    if (ui->total_rounds > (unsigned int)ui->round.count)
        ui->total_rounds = (unsigned int)ui->round.count;
    ui->screen = UI_SCREEN_PLAYING;
    return 1;
}

int UI_TypeChar(UiGame *ui, char c) {
    size_t n;
    if (!ui || ui->screen != UI_SCREEN_PLAYING || c < 32 || c > 126) return 0;
    n = strlen(ui->typed_answer);
    if (n >= sizeof(ui->typed_answer) - 1) return 0;
    ui->typed_answer[n] = c;
    ui->typed_answer[n + 1] = '\0';
    return 1;
}

void UI_Backspace(UiGame *ui) {
    size_t n;
    if (!ui || ui->screen != UI_SCREEN_PLAYING) return;
    n = strlen(ui->typed_answer);
    if (n) ui->typed_answer[n - 1] = '\0';
}

int UI_Submit(UiGame *ui) {
    int result;
    if (!ui || ui->screen != UI_SCREEN_PLAYING || !ui->typed_answer[0]) return 0;
    result = Round_Submit(&ui->round, ui->typed_answer);
    ui->last_was_correct = result;
    ui->rounds_played++;
    if (result) ui->correct_count++;
    else ui->incorrect_count++;
    ui->score = (unsigned int)ui->round.score;
    snprintf(ui->feedback, sizeof(ui->feedback), "%s", Round_Feedback(&ui->round));
    snprintf(ui->explanation, sizeof(ui->explanation), "%s", Round_Explanation(&ui->round));
    ui->screen = UI_SCREEN_FEEDBACK;
    return 1;
}

int UI_Next(UiGame *ui) {
    if (!ui || ui->screen != UI_SCREEN_FEEDBACK) return 0;
    if (ui->rounds_played >= ui->total_rounds) {
        ui->screen = UI_SCREEN_FINISHED;
        return 1;
    }
    Round_Next(&ui->round);
    if (Round_IsFinished(&ui->round)) {
        ui->screen = UI_SCREEN_FINISHED;
        return 1;
    }
    ui->typed_answer[0] = ui->feedback[0] = ui->explanation[0] = '\0';
    ui->screen = UI_SCREEN_PLAYING;
    return 1;
}

void UI_ReturnToMenu(UiGame *ui) { if (ui) ui->screen = UI_SCREEN_MENU; }

const char *UI_CurrentWord(const UiGame *ui) {
    const WordEntry *entry = ui ? Round_Current(&ui->round) : 0;
    return entry ? entry->hint : "";
}
const char *UI_CurrentHint(const UiGame *ui) {
    const WordEntry *entry = ui ? Round_Current(&ui->round) : 0;
    return entry ? entry->rule : "";
}
const char *UI_TypedAnswer(const UiGame *ui) { return ui ? ui->typed_answer : ""; }
