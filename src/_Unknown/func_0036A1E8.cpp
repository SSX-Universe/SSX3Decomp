#include "common.h"
#include "render/garbageman.h"

INCLUDE_ASM("_Unknown/func_0036A1E8", Update__11cGarbageMan);
#ifdef SKIP_ASM
void cGarbageMan::Update()
{
    mCurCan = (mCurCan + 1) % 4;
    cGarbageMan* garbage = mCan[mCurCan];
    while (garbage != 0) {
        cGarbageMan* next = garbage->mNext;
        delete garbage;
        garbage = next;
    }
    mCan[mCurCan] = 0;
}
#endif
