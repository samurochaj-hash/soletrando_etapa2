#include "characters.h"

/* Personagens estilizados com primitivas planas: apresentador e dois
   participantes. Coordenadas em tela 320x240; animação quadro a quadro. */
static int tick;

static void quad(u_long *ot, int x1,int y1,int x2,int y2,int x3,int y3,int x4,int y4,
                 int r,int g,int b) {
    POLY_F4 *p = (POLY_F4*)AllocPrim(sizeof(POLY_F4));
    if(!p) return;
    setPolyF4(p); setRGB0(p,r,g,b);
    setXY4(p,x1,y1,x2,y2,x3,y3,x4,y4);
    AddPrim(ot,p);
}
static void tri(u_long *ot,int x1,int y1,int x2,int y2,int x3,int y3,
                int r,int g,int b) {
    POLY_F3 *p = (POLY_F3*)AllocPrim(sizeof(POLY_F3));
    if(!p) return;
    setPolyF3(p); setRGB0(p,r,g,b); setXY3(p,x1,y1,x2,y2,x3,y3); AddPrim(ot,p);
}
static void person(u_long *ot,int x,int floor,int scale,int shirt,int skin,int pants,int wave) {
    int bob = (tick & 16) ? 1 : 0;
    /* pernas */
    quad(ot,x-8*scale,floor-23*scale,x-1*scale,floor-23*scale,
         x-2*scale,floor,floor-9*scale,x-9*scale, 35,45,100);
    quad(ot,x+1*scale,floor-23*scale,x+8*scale,floor-23*scale,
         x+9*scale,floor,x+2*scale,floor, pants/2,pants/2,pants);
    /* tronco e braços */
    quad(ot,x-12*scale,floor-48*scale+bob,x+12*scale,floor-48*scale+bob,
         x+10*scale,floor-22*scale,x-10*scale,floor-22*scale,shirt,shirt/2,shirt);
    quad(ot,x-12*scale,floor-46*scale+bob,x-19*scale,floor-30*scale,
         x-14*scale,floor-27*scale,x-7*scale,floor-42*scale,skin,skin*3/4,skin/2);
    if(wave) {
        quad(ot,x+8*scale,floor-46*scale+bob,x+14*scale,floor-52*scale,
             x+19*scale,floor-68*scale,x+24*scale,floor-65*scale,skin,skin*3/4,skin/2);
        tri(ot,x+18*scale,floor-68*scale,x+24*scale,floor-65*scale,
            x+27*scale,floor-76*scale,skin,skin*3/4,skin/2);
    } else {
        quad(ot,x+8*scale,floor-46*scale+bob,x+15*scale,floor-30*scale,
             x+10*scale,floor-27*scale,x+5*scale,floor-42*scale,skin,skin*3/4,skin/2);
    }
    /* cabeça, cabelo e detalhe do rosto */
    quad(ot,x-8*scale,floor-65*scale+bob,x+8*scale,floor-65*scale+bob,
         x+7*scale,floor-47*scale+bob,x-7*scale,floor-47*scale+bob,skin,skin*3/4,skin/2);
    quad(ot,x-9*scale,floor-57*scale+bob,x+9*scale,floor-57*scale+bob,
         x+7*scale,floor-66*scale+bob,x-7*scale,floor-66*scale+bob,45,28,20);
    quad(ot,x+2*scale,floor-58*scale+bob,x+4*scale,floor-58*scale+bob,
         x+4*scale,floor-55*scale+bob,x+2*scale,floor-55*scale+bob,20,20,20);
}
void Characters_Init(void){ tick=0; }
void Characters_Update(void){ tick++; if(tick>120) tick=0; }
void Characters_Draw(u_long *ot) {
    /* apresentador ao centro; participantes nos púlpitos laterais */
    person(ot,160,205,1,35,210,55,(tick%48)<24);
    person(ot,72,210,1,40,190,80,0);
    person(ot,248,210,1,65,205,65,0);
}
