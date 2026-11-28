#include "common.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/cAI_incrementEventTimerTick", incrementEventTimerTick__3cAI);
#ifdef SKIP_ASM
void cAI::incrementEventTimerTick()
{
    EventTimerTick++;
}
#endif
