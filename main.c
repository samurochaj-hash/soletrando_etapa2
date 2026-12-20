/* Exemplo de integração da etapa 13.
   Adapte a chamada Characters_Draw ao loop/ordering table da etapa 12. */
#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include "characters.h"

/* Exemplo de uso esperado dentro do loop principal:
   Characters_Init();
   while (1) {
       ... preparar OT e limpar buffer ...
       Characters_Update();
       Stage3D_Draw(NULL, ot);   // palco da etapa 12
       Characters_Draw(ot);      // personagens sobre o palco
       ... DrawOTag(...); VSync(0); alternar buffer ...
   }
*/
int main(void) {
    /* Este arquivo é um guia de integração, não um executável completo.
       Preserve aqui a inicialização de GPU e o loop da etapa anterior. */
    Characters_Init();
    return 0;
}
