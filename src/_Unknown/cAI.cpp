#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ai.h"
#endif
#include "ai/ai.h"

// Out-of-line copies of the inlines in ai/ai.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cAI", getDangerMan__C3cAI);

INCLUDE_ASM("_Unknown/cAI", getNumRiders__C3cAI);

INCLUDE_ASM("_Unknown/cAI", getNumPlayers__3cAI);

INCLUDE_ASM("_Unknown/cAI", getNumComputers__3cAI);

INCLUDE_ASM("_Unknown/cAI", getNumActors__3cAI);

INCLUDE_ASM("_Unknown/cAI", getNumMissionRiders__3cAI);

INCLUDE_ASM("_Unknown/cAI", getRider__3cAIi);

INCLUDE_ASM("_Unknown/cAI", getPlayer__3cAIi);

INCLUDE_ASM("_Unknown/cAI", getComputer__3cAIi);

INCLUDE_ASM("_Unknown/cAI", getActor__3cAIi);

INCLUDE_ASM("_Unknown/cAI", getMissionRider__3cAIi);

INCLUDE_ASM("_Unknown/cAI", setComputerRidersActive__3cAIb);

INCLUDE_ASM("_Unknown/cAI", setComputerActorsActive__3cAIb);

INCLUDE_ASM("_Unknown/cAI", areComputerActorsActive__3cAI);

INCLUDE_ASM("_Unknown/cAI", getAITick__3cAI);

INCLUDE_ASM("_Unknown/cAI", setAITick__3cAIi);

INCLUDE_ASM("_Unknown/cAI", getEventTimerTick__C3cAI);

INCLUDE_ASM("_Unknown/cAI", incrementEventTimerTick__3cAI);
#ifdef SKIP_ASM
void cAI::incrementEventTimerTick()
{
    EventTimerTick++;
}
#endif

INCLUDE_ASM("_Unknown/cAI", setEventTimerTick__3cAIi);

INCLUDE_ASM("_Unknown/cAI", getRaceTimeElapsed__3cAI);

INCLUDE_ASM("_Unknown/cAI", getAIState__C3cAI);

INCLUDE_ASM("_Unknown/cAI", getCountdownTicksLeft__C3cAI);

INCLUDE_ASM("_Unknown/cAI", setCountdownTicksLeft__3cAIi);

INCLUDE_ASM("_Unknown/cAI", setPodiumActor__3cAIi13eBECharacters);

INCLUDE_ASM("_Unknown/cAI", getPodiumActor__3cAIi);

INCLUDE_ASM("_Unknown/cAI", getEndOfRaceTimer__C3cAI);

INCLUDE_ASM("_Unknown/cAI", getFocusMan__3cAI);
