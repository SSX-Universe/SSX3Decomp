#include "common.h"
#include "bx/memman.h"
#include "be/bestatepost.h"

INCLUDE_ASM("_Unknown/cBEPostRaceState_getState", getState__16cBEPostRaceState9eBE_State);
#ifdef SKIP_ASM
cBEState* cBEPostRaceState::getState(eBE_State state)
{
    if (instance == 0) {
        instance = new ("BEPreRace", 0, 0) cBEPostRaceState;
        instance->nextState = state;
    }
    return instance;
}
#endif
