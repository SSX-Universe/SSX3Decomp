#include "common.h"
#include "bx/memman.h"
#include "be/bestatepost.h"
#include "be/bestatepre.h"

INCLUDE_ASM("be/bestate", func_001562B8);

INCLUDE_ASM("be/bestate", getState__16cBEPostRaceState9eBE_State);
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

INCLUDE_ASM("be/bestate", getInterface__16cBEPostRaceState13eBE_Interface);

INCLUDE_ASM("be/bestate", func_001564B0);

INCLUDE_ASM("be/bestate", func_00156510);

INCLUDE_ASM("be/bestate", getState__15cBEPreRaceState9eBE_State);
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

INCLUDE_ASM("be/bestate", getInterface__15cBEPreRaceState13eBE_Interface);

INCLUDE_ASM("be/bestate", func_001566E8);

INCLUDE_ASM("be/bestate", func_00156750);
