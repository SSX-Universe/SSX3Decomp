#include "common.h"
#include "bx/memman.h"
#include "be/bestatepre.h"

INCLUDE_ASM("_Unknown/cBEPreRaceState_getState", getState__15cBEPreRaceState9eBE_State);
#ifdef SKIP_ASM
cBEState* cBEPreRaceState::getState(eBE_State state)
{
    if (instance == 0) {
        instance = new ("BEPreRace", 0, 0) cBEPreRaceState;
        instance->nextState = state;
    }
    return instance;
}
#endif
