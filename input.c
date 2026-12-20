#include <sys/types.h>
#include <libetc.h>
#include "input.h"

void Input_Init(void) {
    PadInit(0);
}

int Input_Read(void) {
    u_long pad = PadRead(0);
    return (int)(pad & 0xFFFF);
}
