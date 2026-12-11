#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CD138", GetState__Q23Snd12CEAXABLKDecf);
#ifdef SKIP_ASM
Snd::XAFSTATE Snd::CEAXABLKDecf::GetState()
{
    XAFSTATE state;
    state.sample1 = xap.sample1;
    state.sample2 = xap.sample2;
    return state;
}
#endif
