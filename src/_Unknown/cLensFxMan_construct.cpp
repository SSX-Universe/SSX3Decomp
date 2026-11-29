#include "common.h"
#include "visualfx/lensfx.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/cLensFxMan_construct", construct__10cLensFxMan);
#ifdef SKIP_ASM
cLensFxMan* cLensFxMan::construct()
{
    return new ("LensFX", 0, 0) cPS2LensFxMan;
}
#endif
