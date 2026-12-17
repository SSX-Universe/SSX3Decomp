// The sound heap's high-water mark (nflstreet2 src/engine/smemhigh.cpp SNDMEM_gethighwater, same body).
#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/smemhigh", SNDMEMI_percentused);
#ifdef SKIP_ASM
// sndgs.mm, the sound heap's header (the asm addresses the member as a symbol of its own).
extern SNDMEMSTATE* D_0050AB1C[];

// The percentage of heapsize used at the low mark.
int SNDMEMI_percentused()
{
    SNDMEMSTATE* state = D_0050AB1C[0];
    return (state->heapsize - state->lowmark) * 100 / state->heapsize;
}
#endif
