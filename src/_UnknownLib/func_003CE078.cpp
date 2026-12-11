#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CE078", GetState__Q23Snd10CMTBLKDecf);
#ifdef SKIP_ASM
Snd::MTFSTATE Snd::CMTBLKDecf::GetState()
{
    MTFSTATE state;
    state.shiftreg = mutstate.shiftreg;
    state.doWholeInit = mdoWholeInit;
    state.bufframes = mbufframes;
    return state;
}
#endif
