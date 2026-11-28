#include "common.h"
#include "bx/memman.h"
#include "fe/feflowstate.h"
#include <string.h>

INCLUDE_ASM("_Unknown/cFEFlowState_setNumStates", func_001A0648__12cFEFlowStatec);
#ifdef SKIP_ASM
void cFEFlowState::func_001A0648(char numStates)
{
    purge();
    mNumStates = numStates;
    mpValues = new ("FEFlowState", 0x100, 0) char[numStates];
    memset(mpValues, 0, numStates);
}
#endif
