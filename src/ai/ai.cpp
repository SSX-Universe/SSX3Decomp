#include "common.h"
#include "ai/ridermetrix.h"
#include "be/beintscore.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "be/be.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("ai/ai", cAI_cAI);

INCLUDE_ASM("ai/ai", _$_3cAI);
#ifdef SKIP_ASM
cAI::~cAI()
{
    shutdown();
    delete FocusMan;
    delete DangerMan;
}
#endif

INCLUDE_ASM("ai/ai", init__3cAI);

INCLUDE_ASM("ai/ai", initAIRiders__3cAI);
#ifdef SKIP_ASM
void cAI::initAIRiders()
{
    NumberOfActorsRequired = 0;
    if (NumberOfMissionRidersLoaded > 0)
    {
        purgeMissionRiders();
    }
    initComputerRiders();
}
#endif

INCLUDE_ASM("ai/ai", initAIActors__3cAIi);
#ifdef SKIP_ASM
// Computer actors are only set up when no game path has been chosen.
void cAI::initAIActors(int numberOfActors)
{
    cBE::getBE()->getInterface(kInt_Newrace);
    if (cBENewRaceInterface::newRace.cGamePath == 0) {
        NumberOfActorsRequired = numberOfActors;
        initComputerActors();
    }
}
#endif

INCLUDE_ASM("ai/ai", func_001289F0);

INCLUDE_ASM("ai/ai", func_00128A10);

INCLUDE_ASM("ai/ai", func_00128A48);

INCLUDE_ASM("ai/ai", reinitMissionRiders__3cAI);
#ifdef SKIP_ASM
void cAI::reinitMissionRiders()
{
    initMissionRiders();
    commonInit(false);
}
#endif

INCLUDE_ASM("ai/ai", update__3cAI);

INCLUDE_ASM("ai/ai", func_00129160);

INCLUDE_ASM("ai/ai", render__3cAI);

INCLUDE_ASM("ai/ai", loadRiders__3cAI);
#ifdef SKIP_ASM
// Loads one rider per call, so the loading is spread over several frames.
void cAI::loadRiders()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++)
    {
        if (Riders[i]->isLoaded())
        {
            continue;
        }
        Riders[i]->loadRider();
        break;
    }
}
#endif

INCLUDE_ASM("ai/ai", restart__3cAI8tAIState);
#ifdef SKIP_ASM
void cAI::restart(tAIState mode)
{
    FocusMan->reset();
    DangerMan->Reset();
    CurrentAIStateHandler = 0;
    CurrentAIState = AIS_Null;
    setAIState(mode);
    commonInit(true);
}
#endif

INCLUDE_ASM("ai/ai", commonInit__3cAIb);

INCLUDE_ASM("ai/ai", func_001298C8);

INCLUDE_ASM("ai/ai", cAI_InitPlayers);

INCLUDE_ASM("ai/ai", initMissionRiders__3cAI);

INCLUDE_ASM("ai/ai", initComputerRiders__3cAI);

INCLUDE_ASM("ai/ai", initComputerActors__3cAI);

INCLUDE_ASM("ai/ai", func_0012A180);

INCLUDE_ASM("ai/ai", func_0012A1F0);

INCLUDE_ASM("ai/ai", func_0012A240);

INCLUDE_ASM("ai/ai", func_0012A250);

INCLUDE_ASM("ai/ai", func_0012A2B0);

INCLUDE_ASM("ai/ai", func_0012A340);

INCLUDE_ASM("ai/ai", func_0012A490);

INCLUDE_ASM("ai/ai", func_0012A4D0);

INCLUDE_ASM("ai/ai", func_0012A4F0);

INCLUDE_ASM("ai/ai", func_0012A558__Fv);
#ifdef SKIP_ASM
void func_0012A558() {}
#endif

INCLUDE_ASM("ai/ai", func_0012A560);

INCLUDE_ASM("ai/ai", func_0012A768);

INCLUDE_ASM("ai/ai", func_0012A998);

INCLUDE_ASM("ai/ai", func_0012AA78);

INCLUDE_ASM("ai/ai", func_0012AB20);

INCLUDE_ASM("ai/ai", func_0012ABD0);

INCLUDE_ASM("ai/ai", func_0012AC48);

INCLUDE_ASM("ai/ai", func_0012ACF8);

INCLUDE_ASM("ai/ai", func_0012AD70);

INCLUDE_ASM("ai/ai", func_0012ADC0);

INCLUDE_ASM("ai/ai", func_0012AE38);

INCLUDE_ASM("ai/ai", func_0012AED0);

INCLUDE_ASM("ai/ai", purgeMissionRiders__3cAI);

INCLUDE_ASM("ai/ai", func_0012B000);

INCLUDE_ASM("ai/ai", func_0012B030);

INCLUDE_ASM("ai/ai", func_0012B060);

INCLUDE_ASM("ai/ai", shutdown__3cAI);

INCLUDE_ASM("ai/ai", resetRidersStatTotals__3cAI);
#ifdef SKIP_ASM
// Hands each rider's totals to the score interface, then clears them.
void cAI::resetRidersStatTotals()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        cBEScoreInterface::processRiderStats(i, &Riders[i]->RiderMetrix->Totals);
        Riders[i]->RiderMetrix->resetTotals();
    }
}
#endif

INCLUDE_ASM("ai/ai", func_0012B200);

INCLUDE_ASM("ai/ai", loadAnims__3cAI);

INCLUDE_ASM("ai/ai", finishRemotePlayer__3cAI);

INCLUDE_ASM("ai/ai", func_0012B420);

INCLUDE_ASM("ai/ai", applyPlayerRulesCustom__3cAIP7cPlayeri);

INCLUDE_ASM("ai/ai", applyComputerRulesCustom__3cAIP9cComputer);

INCLUDE_ASM("ai/ai", updateOverlapList__3cAI);
#ifdef SKIP_ASM
void cAI::updateOverlapList()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++)
    {
        Riders[i]->updateOverlapList();
    }
}
#endif

INCLUDE_ASM("ai/ai", writeToReplayFrame__3cAIP15cReplayFramePtr);

INCLUDE_ASM("ai/ai", cAI_readFromReplayFrame);

INCLUDE_ASM("ai/ai", setPodiumActorList__3cAIP13eBECharacters);
#ifdef SKIP_ASM
void cAI::setPodiumActorList(eBECharacters* list)
{
    for (int i = 0; i < 2; i++)
    {
        PodiumActorList[i] = list[i];
    }
}
#endif

INCLUDE_ASM("ai/ai", func_0012BAF0);

INCLUDE_ASM("ai/ai", func_0012BB20);

