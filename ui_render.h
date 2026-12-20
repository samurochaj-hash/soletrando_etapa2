#ifndef UI_RENDER_H
#define UI_RENDER_H

#include "ui_round.h"

/* Adaptador simples: substitua os comentários por primitivas gráficas do SDK PS1. */
typedef struct {
    void (*clear)(void);
    void (*text)(int x, int y, const char *value);
    void (*box)(int x, int y, int w, int h, unsigned int color);
} UiRenderer;

void UI_Render(const UiGame *ui, const UiRenderer *renderer);

#endif
