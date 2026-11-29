#include "common.h"
#include "bx/memman.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/cBezierMan_construct", construct__10cBezierMan);

#ifdef SKIP_ASM
cBezierMan* cBezierMan::construct()
{
    return new ("PS2BezierMan", 0, 0) cPS2BezierMan;
}
#endif
