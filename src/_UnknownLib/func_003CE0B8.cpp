#include "common.h"
#include "sndblkdecf.h"

INCLUDE_ASM("_UnknownLib/func_003CE0B8", SetState__Q23Snd10CMTBLKDecfPQ23Snd8MTFSTATEi);
#ifdef SKIP_ASM
void Snd::CMTBLKDecf::SetState(MTFSTATE* pstate, int ignoresamples)
{
    mutstate.shiftreg = pstate->shiftreg;
    mdoWholeInit = pstate->doWholeInit;
    mbufframes = pstate->bufframes;
}
#endif
