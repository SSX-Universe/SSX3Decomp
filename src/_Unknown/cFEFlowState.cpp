#include "common.h"
#include "bx/memman.h"
#include "fe/feflowstate.h"
#include <string.h>

INCLUDE_ASM("_Unknown/cFEFlowState", setNumStates__12cFEFlowStatec);
#ifdef SKIP_ASM
void cFEFlowState::setNumStates(char numStates)
{
    purge();
    mNumStates = numStates;
    mpValues = new ("FEFlowState", 0x100, 0) char[numStates];
    memset(mpValues, 0, numStates);
}
#endif

INCLUDE_ASM("_Unknown/cFEFlowState", purge__12cFEFlowState);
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

INCLUDE_ASM("_Unknown/cFEFlowState", getValue__12cFEFlowStatec);
#ifdef SKIP_ASM
char cFEFlowState::getValue(char state)
{
    return mpValues[state];
}
#endif

INCLUDE_ASM("_Unknown/cFEFlowState", setValue__12cFEFlowStatecc);
#ifdef SKIP_ASM
void cFEFlowState::setValue(char state, char value)
{
    mpValues[state] = value;
}
#endif
