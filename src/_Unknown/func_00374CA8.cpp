#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/func_00374CA8", _$_10cBezierMan);
#ifdef SKIP_ASM
cBezierMan::~cBezierMan()
{
    TheBezierMan = 0;
}
#endif
