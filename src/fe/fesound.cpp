#include "common.h"
#include "fe/fesound.h"

INCLUDE_ASM("fe/fesound", __8cOVSound);
#ifdef SKIP_ASM
cOVSound::cOVSound()
{
    mDummyVar = 0;
}
#endif

