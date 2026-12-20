#ifndef SOLETRANDO_STAGE3D_H
#define SOLETRANDO_STAGE3D_H
#include <libgpu.h>
#include <libgte.h>
#include <libetc.h>

/* Adiciona um palco de auditório estilizado ao ordering table.
 * Coordenadas em pixels da tela; desenho 2D com perspectiva simulada,
 * adequado como primeira camada visual enquanto o pipeline 3D GTE é integrado.
 */
void Stage3D_Draw(DR_ENV *unused, u_long *ot);
#endif
