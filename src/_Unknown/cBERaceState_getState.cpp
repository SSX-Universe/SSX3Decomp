#include "common.h"
#include "bx/memman.h"
#include "be/bestaterace.h"

INCLUDE_ASM("_Unknown/cBERaceState_getState", getState__12cBERaceState9eBE_State);
#ifdef SKIP_ASM
cBEState* cBERaceState::getState(eBE_State state)
{
    if (instance == 0) {
        instance = new ("BERace", 0, 0) cBERaceState;
        instance->nextState = state;
    }
    return instance;
}
#endif
