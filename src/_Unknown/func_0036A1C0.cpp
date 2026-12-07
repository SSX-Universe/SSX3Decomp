#include "common.h"
#include "render/garbageman.h"

INCLUDE_ASM("_Unknown/func_0036A1C0", Trash__11cGarbageMan);
#ifdef SKIP_ASM
void cGarbageMan::Trash()
{
    mNext = mCan[mCurCan];
    mCan[mCurCan] = this;
}
#endif
