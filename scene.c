#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "scene.h"

static void DrawQuad(int x0, int y0, int x1, int y1,
                     unsigned char r, unsigned char g, unsigned char b) {
    POLY_F4 p;
    setPolyF4(&p);
    setRGB0(&p, r, g, b);
    setXY4(&p, x0, y0, x1, y0, x0, y1, x1, y1);
    DrawPrim(&p);
}

static void DrawPerson(int x, int y, int color, int frame) {
    POLY_F4 head, body, legs, arm;
    int bob = (frame & 16) ? 1 : 0;

    setPolyF4(&head);
    setRGB0(&head, 245, 190, 145);
    setXY4(&head, x-5, y-27+bob, x+5, y-27+bob,
                   x-5, y-17+bob, x+5, y-17+bob);
    DrawPrim(&head);

    setPolyF4(&body);
    setRGB0(&body, (color ? 40 : 35), (color ? 110 : 70), (color ? 220 : 180));
    setXY4(&body, x-8, y-17+bob, x+8, y-17+bob,
                   x-8, y+3+bob, x+8, y+3+bob);
    DrawPrim(&body);

    setPolyF4(&legs);
    setRGB0(&legs, 35, 35, 55);
    setXY4(&legs, x-7, y+3+bob, x+7, y+3+bob,
                   x-6, y+17+bob, x+6, y+17+bob);
    DrawPrim(&legs);

    setPolyF4(&arm);
    setRGB0(&arm, 245, 190, 145);
    if (color && (frame & 32)) {
        setXY4(&arm, x+7, y-16+bob, x+12, y-20+bob,
                       x+12, y-4+bob, x+7, y-2+bob);
    } else {
        setXY4(&arm, x-12, y-14+bob, x-7, y-14+bob,
                       x-7, y+1+bob, x-12, y+1+bob);
    }
    DrawPrim(&arm);
}

void Scene_Init(void) {
    /* Reservado para inicialização de recursos da cena. */
}

void Scene_Draw(int frame, int selected) {
    /* Fundo e painel do programa */
    DrawQuad(0, 0, 320, 240, 12, 18, 52);
    DrawQuad(18, 18, 302, 90, 25, 50, 125);
    DrawQuad(28, 27, 292, 78, 245, 165, 35);

    /* Piso em perspectiva simplificada */
    DrawQuad(0, 150, 320, 240, 28, 35, 82);
    DrawQuad(0, 150, 320, 156, 70, 80, 145);

    /* Púlpitos */
    DrawQuad(35, 132, 105, 185, 40, 150, 210);
    DrawQuad(215, 132, 285, 185, 210, 75, 55);

    /* Apresentador central e dois participantes */
    DrawPerson(160, 137, 1, frame);
    DrawPerson(70, 122, 0, frame + (selected == 0 ? 32 : 0));
    DrawPerson(250, 122, 0, frame + (selected == 1 ? 32 : 0));

    /* Indicador da seleção */
    if (selected == 0) DrawQuad(45, 190, 95, 194, 255, 220, 40);
    else DrawQuad(225, 190, 275, 194, 255, 220, 40);
}
