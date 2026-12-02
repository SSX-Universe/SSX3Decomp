#include "common.h"
#include "render/ps2graphicsman.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/func_00375A08", construct__12cGraphicsMan);
#ifdef SKIP_ASM
// The PS2 build always makes the PS2 graphics manager.
cGraphicsMan* cGraphicsMan::construct()
{
    return new ("PS2GraphicsMan", 0, 0) cPS2GraphicsMan;
}
#endif
