#include "common.h"
#include "debug.h"

INCLUDE_ASM("_UnknownLib/PRINT_movedevice", PRINT_movedevice__F11PRINTDEVICEi);
#ifdef SKIP_ASM
void PRINT_movedevice(PRINTDEVICE device, int state)
{
    PRINTdevicelist[device].enabled = state;
}
#endif
