#include "common.h"
#include "fe/feflowstate.h"

INCLUDE_ASM("_Unknown/func_001A06B0", purge__12cFEFlowState);
#ifdef SKIP_ASM
void cFEFlowState::purge()
{
    if (mpValues) {
        delete[] mpValues;
        mpValues = 0;
    }
    mNumStates = 0;
}
#endif
