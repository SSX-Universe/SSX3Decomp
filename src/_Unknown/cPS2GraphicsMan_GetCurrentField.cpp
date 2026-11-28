#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_GetCurrentField", GetCurrentField__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The GS control and status register (GS_CSR). Bit 13 is FIELD.
int cPS2GraphicsMan::GetCurrentField()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 13) & 1;
}
#endif
