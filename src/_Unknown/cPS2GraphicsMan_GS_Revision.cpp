#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_GS_Revision", GS_Revision__15cPS2GraphicsMan);

#ifdef SKIP_ASM
// The GS chip's revision (GS_CSR bits 16-23).
int cPS2GraphicsMan::GS_Revision()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 16) & 0xFF;
}
#endif
