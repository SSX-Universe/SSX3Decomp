// Out-of-line copies of the inlines in ai.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ai.h"
#endif
#include "ai/ai.h"

INCLUDE_ASM("inline/ai_144068", OnLoseState__15cAIStateHandlerR3cAI);
#ifdef SKIP_ASM
void cAIStateHandler::OnLoseState(cAI& ai) {}
#endif

INCLUDE_ASM("inline/ai_144068", getDangerMan__C3cAI);

INCLUDE_ASM("inline/ai_144068", getNumRiders__C3cAI);

INCLUDE_ASM("inline/ai_144068", getNumPlayers__3cAI);

INCLUDE_ASM("inline/ai_144068", getNumComputers__3cAI);

INCLUDE_ASM("inline/ai_144068", getNumActors__3cAI);

INCLUDE_ASM("inline/ai_144068", getNumMissionRiders__3cAI);

INCLUDE_ASM("inline/ai_144068", getRider__3cAIi);

INCLUDE_ASM("inline/ai_144068", getPlayer__3cAIi);

INCLUDE_ASM("inline/ai_144068", getComputer__3cAIi);

INCLUDE_ASM("inline/ai_144068", getActor__3cAIi);

INCLUDE_ASM("inline/ai_144068", getMissionRider__3cAIi);

INCLUDE_ASM("inline/ai_144068", setComputerRidersActive__3cAIb);

INCLUDE_ASM("inline/ai_144068", setComputerActorsActive__3cAIb);

INCLUDE_ASM("inline/ai_144068", getComputerActorsActive__3cAI);

INCLUDE_ASM("inline/ai_144068", getAITick__3cAI);

INCLUDE_ASM("inline/ai_144068", setAITick__3cAIi);

INCLUDE_ASM("inline/ai_144068", getEventTimerTick__C3cAI);

INCLUDE_ASM("inline/ai_144068", incrementEventTimerTick__3cAI);

INCLUDE_ASM("inline/ai_144068", setEventTimerTick__3cAIi);

INCLUDE_ASM("inline/ai_144068", getRaceTimeElapsed__3cAI);

INCLUDE_ASM("inline/ai_144068", getAIState__C3cAI);

INCLUDE_ASM("inline/ai_144068", getCountdownTicksLeft__C3cAI);

INCLUDE_ASM("inline/ai_144068", setCountdownTicksLeft__3cAIi);

INCLUDE_ASM("inline/ai_144068", setPodiumActor__3cAIi13eBECharacters);

INCLUDE_ASM("inline/ai_144068", getPodiumActor__3cAIi);

INCLUDE_ASM("inline/ai_144068", getEndOfRaceTimer__C3cAI);

INCLUDE_ASM("inline/ai_144068", getFocusMan__3cAI);
