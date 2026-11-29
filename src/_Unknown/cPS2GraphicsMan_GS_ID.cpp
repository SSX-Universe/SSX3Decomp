#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_GS_ID", GS_ID__15cPS2GraphicsMan);

#ifdef SKIP_ASM
// The GS chip's ID (GS_CSR bits 24-31).
int cPS2GraphicsMan::GS_ID()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 24) & 0xFF;
}
#endif
