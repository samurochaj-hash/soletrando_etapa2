#ifndef SOLETRANDO_CHARACTERS_H
#define SOLETRANDO_CHARACTERS_H
#include <libgpu.h>
#include <libgte.h>
#include <libetc.h>

/* Desenha figuras 2D em estilo low-poly sobre o palco PS1. */
void Characters_Init(void);
void Characters_Update(void);
void Characters_Draw(u_long *ot);
#endif
