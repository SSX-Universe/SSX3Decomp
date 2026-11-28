#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_PageFlip", PageFlip__15cPS2GraphicsManb);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PageFlip(bool flag)
{
    func_00382AF0(flag, true);
}
#endif
