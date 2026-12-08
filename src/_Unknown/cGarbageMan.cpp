#include "common.h"
#include "render/garbageman.h"

INCLUDE_ASM("_Unknown/cGarbageMan", Trash__11cGarbageMan);
#ifdef SKIP_ASM
void cGarbageMan::Trash()
{
    mNext = mCan[mCurCan];
    mCan[mCurCan] = this;
}
#endif

INCLUDE_ASM("_Unknown/cGarbageMan", Update__11cGarbageMan);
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

INCLUDE_ASM("_Unknown/cGarbageMan", Purge__11cGarbageMan);
#ifdef SKIP_ASM
void cGarbageMan::Purge()
{
    for (int i = 3; i >= 0; i--) {
        Update();
    }
}
#endif
