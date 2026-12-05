#include "common.h"
#include "render/bezierman.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("render/bezierman", __10cBezierMan);
#ifdef SKIP_ASM
cBezierMan::cBezierMan()
{
    TheBezierMan = this;
}
#endif

INCLUDE_ASM("render/bezierman", _$_10cBezierMan);
#ifdef SKIP_ASM
cBezierMan::~cBezierMan()
{
    TheBezierMan = 0;
}
#endif
