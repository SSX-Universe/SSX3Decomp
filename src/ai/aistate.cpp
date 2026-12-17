#include "common.h"
#include "ai/ai.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "network/gamecomm.h"

#ifndef SKIP_ASM
// The .sdata literals of forceAIState, which is still linked from asm and reaches them by name. Like
// INCLUDE_RODATA, they exist only while the asm is linked: the C++ bodies emit their own literals.
char D_004A0E90[] = "PreRace";
char D_004A0E98[] = "Race";
char D_004A0EA0[] = "EndRace";
#endif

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

INCLUDE_RODATA("ai/aistate", D_00456C58);

INCLUDE_RODATA("ai/aistate", D_00456C68);

INCLUDE_RODATA("ai/aistate", D_00456C78);

INCLUDE_RODATA("ai/aistate", D_00456C88);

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
#ifdef SKIP_ASM
void cAI::AIStateUpdate()
{
    if (PreviousAIState != CurrentAIState) {
        if (PreviousAIStateHandler != 0) {
            PreviousAIStateHandler->OnLoseState(*this);
        }
        CurrentAIStateHandler->OnGainState(*this);
        PreviousAIStateHandler = 0;
        PreviousAIState = CurrentAIState;
    }
    CurrentAIStateHandler->OnUpdate(*this);
}
#endif

INCLUDE_ASM("ai/aistate", OnGainState__16cGameInitHandlerR3cAI);
#ifdef SKIP_ASM
void cGameInitHandler::OnGainState(cAI& ai) {}
#endif

INCLUDE_ASM("ai/aistate", OnUpdate__16cGameInitHandlerR3cAI);
#ifdef SKIP_ASM
void cGameInitHandler::OnUpdate(cAI& ai)
{
    ai.setAIState(AIS_Freeride);
}
#endif

INCLUDE_ASM("ai/aistate", OnLoseState__16cGameInitHandlerR3cAI);
#ifdef SKIP_ASM
void cGameInitHandler::OnLoseState(cAI& ai) {}
#endif

INCLUDE_ASM("ai/aistate", OnGainState__16cFreerideHandlerR3cAI);
#ifdef SKIP_ASM
void cFreerideHandler::OnGainState(cAI& ai)
{
    ai.ComputerRidersActive = false;
}
#endif

INCLUDE_ASM("ai/aistate", OnUpdate__16cFreerideHandlerR3cAI);
#ifdef SKIP_ASM
void cFreerideHandler::OnUpdate(cAI& ai)
{
    ai.setAIState(AIS_Race);
}
#endif

INCLUDE_ASM("ai/aistate", OnLoseState__16cFreerideHandlerR3cAI);
#ifdef SKIP_ASM
void cFreerideHandler::OnLoseState(cAI& ai) {}
#endif

INCLUDE_ASM("ai/aistate", OnGainState__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnGainState(cAI& ai)
{
    ai.EventTimerTick = 0;
    mState = 0;
}
#endif

INCLUDE_ASM("ai/aistate", OnUpdate__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnUpdate(cAI& ai) {}
#endif

INCLUDE_ASM("ai/aistate", OnLoseState__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnLoseState(cAI& ai) {}
#endif

INCLUDE_ASM("ai/aistate", OnGainState__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnGainState(cAI& ai)
{
    ai.CountdownTicksLeft = 180;
}
#endif

INCLUDE_ASM("ai/aistate", OnUpdate__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnUpdate(cAI& ai)
{
    int CurrentTicksLeft = ai.CountdownTicksLeft;
    if (CurrentTicksLeft <= 0) {
        ai.setAIState(AIS_Race);
    } else {
        ai.CountdownTicksLeft = CurrentTicksLeft - 1;
    }
}
#endif

INCLUDE_ASM("ai/aistate", OnLoseState__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnLoseState(cAI& ai)
{
    ai.CountdownTicksLeft = 0;
}
#endif

INCLUDE_ASM("ai/aistate", OnGainState__12cRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cRaceHandler::OnGainState(cAI& ai)
{
    if (cGameComm::mGameComm != 0) {
        cGameComm::mGameComm->gameStartRace();
    }
}
#endif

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
#ifdef SKIP_ASM
void cEndRaceHandler::OnGainState(cAI& ai)
{
    if (cGameComm::mGameComm != 0) {
        cGameComm::mGameComm->gameEnded();
    }
}
#endif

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

INCLUDE_ASM("ai/aistate", OnUpdate__16cShutdownHandlerR3cAI);
#ifdef SKIP_ASM
void cShutdownHandler::OnUpdate(cAI& ai) {}
#endif

INCLUDE_ASM("ai/aistate", OnLoseState__16cShutdownHandlerR3cAI);
#ifdef SKIP_ASM
void cShutdownHandler::OnLoseState(cAI& ai) {}
#endif
