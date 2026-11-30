#include "common.h"
#include "ai/ai.h"
#include "main/ssxapp.h"
#include "main/game.h"

INCLUDE_ASM("ai/aistate", setAIState__3cAI8tAIState);
#ifdef SKIP_ASM
void cAI::setAIState(tAIState state)
{
    if (state != CurrentAIState) {
        PreviousAIState = CurrentAIState;
        PreviousAIStateHandler = CurrentAIStateHandler;
        forceAIState(state);
    }
}
#endif

INCLUDE_ASM("ai/aistate", forceAIState__3cAI8tAIState);
#ifdef SKIP_ASM
void cAI::forceAIState(tAIState state)
{
    switch (state) {
    case AIS_GameInit:
        CurrentAIState = AIS_GameInit;
        AIStateName = "GameInit";
        CurrentAIStateHandler = &GameInitHandler;
        break;
    case AIS_Freeride:
        CurrentAIState = AIS_Freeride;
        AIStateName = "Freeride";
        CurrentAIStateHandler = &FreerideHandler;
        break;
    case AIS_PreRace:
        CurrentAIState = AIS_PreRace;
        AIStateName = "PreRace";
        CurrentAIStateHandler = &PreRaceHandler;
        break;
    case AIS_Countdown:
        CurrentAIState = AIS_Countdown;
        AIStateName = "Countdown";
        CurrentAIStateHandler = &CountdownHandler;
        break;
    case AIS_Race:
        CurrentAIState = AIS_Race;
        AIStateName = "Race";
        CurrentAIStateHandler = &RaceHandler;
        break;
    case AIS_EndRace:
        CurrentAIState = AIS_EndRace;
        AIStateName = "EndRace";
        CurrentAIStateHandler = &EndRaceHandler;
        break;
    case AIS_Shutdown:
        CurrentAIState = AIS_Shutdown;
        AIStateName = "Shutdown";
        CurrentAIStateHandler = &ShutdownHandler;
        break;
    default:
        CurrentAIStateHandler = 0;
        AIStateName = 0;
        CurrentAIState = AIS_Null;
        break;
    }
}
#endif

INCLUDE_ASM("ai/aistate", AIStateUpdate__3cAI);

INCLUDE_ASM("ai/aistate", func_00113CB8__Fv);
#ifdef SKIP_ASM
void func_00113CB8() {}
#endif

INCLUDE_ASM("ai/aistate", func_00113CC0);

INCLUDE_ASM("ai/aistate", func_00113CE0__Fv);
#ifdef SKIP_ASM
void func_00113CE0() {}
#endif

INCLUDE_ASM("ai/aistate", func_00113CE8);

INCLUDE_ASM("ai/aistate", func_00113CF0);

INCLUDE_ASM("ai/aistate", func_00113D10__Fv);
#ifdef SKIP_ASM
void func_00113D10() {}
#endif

INCLUDE_ASM("ai/aistate", func_00113D18);

INCLUDE_ASM("ai/aistate", func_00113D28__Fv);
#ifdef SKIP_ASM
void func_00113D28() {}
#endif

INCLUDE_ASM("ai/aistate", func_00113D30__Fv);
#ifdef SKIP_ASM
void func_00113D30() {}
#endif

INCLUDE_ASM("ai/aistate", func_00113D38);

INCLUDE_ASM("ai/aistate", func_00113D48);

INCLUDE_ASM("ai/aistate", func_00113D80);

INCLUDE_ASM("ai/aistate", _$_12cRaceHandler);

INCLUDE_ASM("ai/aistate", OnUpdate__12cRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cRaceHandler::OnUpdate(cAI& ai)
{
    ai.EventTimerTick++;
    if (ai.isRaceFinished() == true) {
        ai.setAIState(AIS_EndRace);
        SSXApp->Game->setState(5, 0, false);
    }
}
#endif

INCLUDE_ASM("ai/aistate", OnGainState__15cEndRaceHandlerR3cAI);

INCLUDE_ASM("ai/aistate", OnUpdate__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::OnUpdate(cAI& ai) {}
#endif

INCLUDE_ASM("ai/aistate", OnLoseState__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::OnLoseState(cAI& ai) {}
#endif

INCLUDE_ASM("ai/aistate", OnGainState__16cShutdownHandlerR3cAI);
#ifdef SKIP_ASM
void cShutdownHandler::OnGainState(cAI& ai)
{
    ai.shutdown();
}
#endif

