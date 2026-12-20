#include "stage3d.h"
#include <stdint.h>

static POLY_G4 floor_poly;
static POLY_G4 back_wall;
static POLY_G4 left_wing;
static POLY_G4 right_wing;
static POLY_G4 podium;
static POLY_F4 screen_panel;

void Stage3D_Draw(DR_ENV *unused, u_long *ot) {
    (void)unused;

    /* Fundo e laterais: quadriláteros coloridos com perspectiva de palco. */
    setPolyG4(&back_wall);
    setXY4(&back_wall, 36, 28, 284, 28, 250, 132, 70, 132);
    setRGB0(&back_wall, 24, 32, 112);
    setRGB1(&back_wall, 44, 20, 100);
    setRGB2(&back_wall, 10, 12, 52);
    setRGB3(&back_wall, 18, 24, 76);
    addPrim(ot, &back_wall);

    setPolyG4(&left_wing);
    setXY4(&left_wing, 0, 40, 36, 28, 70, 132, 0, 184);
    setRGB0(&left_wing, 12, 48, 112);
    setRGB1(&left_wing, 44, 84, 180);
    setRGB2(&left_wing, 12, 20, 72);
    setRGB3(&left_wing, 4, 12, 48);
    addPrim(ot, &left_wing);

    setPolyG4(&right_wing);
    setXY4(&right_wing, 284, 28, 319, 40, 319, 184, 250, 132);
    setRGB0(&right_wing, 44, 20, 100);
    setRGB1(&right_wing, 12, 48, 112);
    setRGB2(&right_wing, 4, 12, 48);
    setRGB3(&right_wing, 12, 20, 72);
    addPrim(ot, &right_wing);

    /* Piso em trapézio: cria profundidade visual. */
    setPolyG4(&floor_poly);
    setXY4(&floor_poly, 0, 184, 319, 184, 250, 132, 70, 132);
    setRGB0(&floor_poly, 16, 18, 54);
    setRGB1(&floor_poly, 16, 18, 54);
    setRGB2(&floor_poly, 56, 28, 100);
    setRGB3(&floor_poly, 56, 28, 100);
    addPrim(ot, &floor_poly);

    /* Painel central do programa. */
    setPolyF4(&screen_panel);
    setXY4(&screen_panel, 92, 44, 228, 44, 218, 96, 102, 96);
    setRGB0(&screen_panel, 245, 188, 32);
    addPrim(ot, &screen_panel);

    /* Púlpito em primeiro plano. */
    setPolyG4(&podium);
    setXY4(&podium, 116, 126, 204, 126, 218, 174, 102, 174);
    setRGB0(&podium, 230, 48, 40);
    setRGB1(&podium, 255, 112, 48);
    setRGB2(&podium, 112, 16, 36);
    setRGB3(&podium, 164, 28, 40);
    addPrim(ot, &podium);
}
