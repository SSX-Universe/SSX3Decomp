// Out-of-line copies of the inlines in ai.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ai.h"
#endif
#include "ai/ai.h"

INCLUDE_ASM("inline/ai_144070", OnLoseState__15cAIStateHandlerR3cAI);
#ifdef SKIP_ASM
void cAIStateHandler::OnLoseState(cAI& ai) {}
#endif

INCLUDE_ASM("inline/ai_144070", getDangerMan__C3cAI);

INCLUDE_ASM("inline/ai_144070", getNumRiders__C3cAI);

INCLUDE_ASM("inline/ai_144070", getNumPlayers__3cAI);

INCLUDE_ASM("inline/ai_144070", getNumComputers__3cAI);

INCLUDE_ASM("inline/ai_144070", getNumActors__3cAI);

INCLUDE_ASM("inline/ai_144070", getNumMissionRiders__3cAI);

INCLUDE_ASM("inline/ai_144070", getRider__3cAIi);

INCLUDE_ASM("inline/ai_144070", getPlayer__3cAIi);

INCLUDE_ASM("inline/ai_144070", getComputer__3cAIi);

INCLUDE_ASM("inline/ai_144070", getActor__3cAIi);

INCLUDE_ASM("inline/ai_144070", getMissionRider__3cAIi);

INCLUDE_ASM("inline/ai_144070", setComputerRidersActive__3cAIb);

INCLUDE_ASM("inline/ai_144070", setComputerActorsActive__3cAIb);

INCLUDE_ASM("inline/ai_144070", getComputerActorsActive__3cAI);

INCLUDE_ASM("inline/ai_144070", getAITick__3cAI);

INCLUDE_ASM("inline/ai_144070", setAITick__3cAIi);

INCLUDE_ASM("inline/ai_144070", getEventTimerTick__C3cAI);

INCLUDE_ASM("inline/ai_144070", incrementEventTimerTick__3cAI);

INCLUDE_ASM("inline/ai_144070", setEventTimerTick__3cAIi);

INCLUDE_ASM("inline/ai_144070", getRaceTimeElapsed__3cAI);

INCLUDE_ASM("inline/ai_144070", getAIState__C3cAI);

INCLUDE_ASM("inline/ai_144070", getCountdownTicksLeft__C3cAI);

INCLUDE_ASM("inline/ai_144070", setCountdownTicksLeft__3cAIi);

INCLUDE_ASM("inline/ai_144070", setPodiumActor__3cAIi13eBECharacters);

INCLUDE_ASM("inline/ai_144070", getPodiumActor__3cAIi);

INCLUDE_ASM("inline/ai_144070", getEndOfRaceTimer__C3cAI);

INCLUDE_ASM("inline/ai_144070", getFocusMan__3cAI);
