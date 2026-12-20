#include "ui_render.h"
#include <stdio.h>

void UI_Render(const UiGame *ui, const UiRenderer *r) {
    char line[96];
    if (!ui || !r || !r->clear || !r->text) return;
    r->clear();

    if (ui->screen == UI_SCREEN_MENU) {
        r->text(32, 32, "SOLETRANDO 3D");
        r->text(32, 64, "Pressione iniciar para jogar");
        return;
    }

    if (ui->screen == UI_SCREEN_PLAYING) {
        r->text(24, 16, "SOLETRANDO 3D");
        snprintf(line, sizeof(line), "Rodada: %u/%u", ui->rounds_played + 1, ui->total_rounds);
        r->text(24, 40, line);
        snprintf(line, sizeof(line), "Pontos: %u", ui->score);
        r->text(24, 56, line);
        r->text(24, 88, "Digite a palavra ou resposta:");
        r->text(24, 112, UI_TypedAnswer(ui));
        r->text(24, 160, UI_CurrentHint(ui));
        r->text(24, 208, "X: confirmar | Quadrado: apagar");
        return;
    }

    if (ui->screen == UI_SCREEN_FEEDBACK) {
        r->text(24, 24, ui->feedback);
        r->text(24, 64, ui->explanation);
        r->text(24, 208, "X: proxima rodada");
        return;
    }

    if (ui->screen == UI_SCREEN_FINISHED) {
        r->text(24, 24, "FIM DE JOGO!");
        snprintf(line, sizeof(line), "Pontuacao final: %u", ui->score);
        r->text(24, 64, line);
        snprintf(line, sizeof(line), "Acertos: %u  Erros: %u", ui->correct_count, ui->incorrect_count);
        r->text(24, 88, line);
        r->text(24, 208, "Start: voltar ao menu");
    }
}
