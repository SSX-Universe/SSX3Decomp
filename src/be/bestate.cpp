#include "common.h"
#include "bx/memman.h"
#include "be/bestatepost.h"
#include "be/bestatepre.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/beintcharacter.h"
#include "be/beintstat.h"
#include "be/beintoption.h"
#include "be/beintsavefile.h"
#include "be/beintnetwork.h"
#include "be/beintscore.h"
#include "be/beintbagt.h"
#include "be/beintecon.h"
#include "be/beintmission.h"
#include "be/beintaggression.h"
#include "be/beintreward.h"

// Creates the interface at slot 9 (see docs/unnamed_symbols.md).
cBEInterface* func_0014ABE0();

INCLUDE_ASM("be/bestate", gotoNextState__8cBEState);
#ifdef SKIP_ASM
void cBEState::gotoNextState()
{
    cBE::aBEState[cBE::currentState]->onExit();
    cBE::currentState = nextState;
    cBE::aBEState[cBE::currentState]->onEnter();
}
#endif

INCLUDE_ASM("be/bestate", getState__16cBEPostRaceState9eBE_State);
#ifdef SKIP_ASM
cBEState* cBEPostRaceState::getState(eBE_State state)
{
    if (instance == 0) {
        instance = new ("BEPreRace", 0, 0) cBEPostRaceState;
        instance->nextState = state;
    }
    return instance;
}
#endif

INCLUDE_RODATA("be/bestate", D_0045A8A8);

INCLUDE_ASM("be/bestate", getInterface__16cBEPostRaceState13eBE_Interface);
#ifdef SKIP_ASM
// Every interface is reachable in every state; the cases follow retail's block order.
cBEInterface* cBEPostRaceState::getInterface(eBE_Interface kind)
{
    switch (kind) {
    case kInt_Newrace:
        return cBENewRaceInterface::getThis();
    case kInt_Newplayer:
        return cBENewPlayerInterface::getThis();
    case kInt_Character:
        return cBECharacterInterface::getThis();
    case kInt_Stat:
        return cBEStatInterface::getThis();
    case kInt_Option:
        return cBEOptionInterface::getThis();
    case kInt_Save:
        return cBESaveInterface::getThis();
    case kInt_Network:
        return cBENetworkInterface::getThis();
    case kInt_Score:
        return cBEScoreInterface::getThis();
    case kInt_Unknown9:
        return func_0014ABE0();
    case kInt_BAGT:
        return cBEBAGTInterface::getThis();
    case kInt_Economy:
        return cBEEconInterface::getThis();
    case kInt_Mission:
        return cBEMissionInterface::getThis();
    case kInt_Aggression:
        return cBEAggressionInterface::getThis();
    case kInt_Reward:
        return cBERewardInterface::getThis();
    }
    return 0;
}
#endif

INCLUDE_ASM("be/bestate", onExit__16cBEPostRaceState);
#ifdef SKIP_ASM
// The back end leaves this state: every interface it serves is switched off.
void cBEPostRaceState::onExit()
{
    cBENewPlayerInterface::instance->bIsActive = false;
    cBECharacterInterface::instance->bIsActive = false;
    cBEStatInterface::instance->bIsActive = false;
    cBEOptionInterface::instance->bIsActive = false;
    cBESaveInterface::instance->bIsActive = false;
    cBENetworkInterface::instance->bIsActive = false;
    cBEScoreInterface::instance->bIsActive = false;
    cBEBAGTInterface::instance->bIsActive = false;
    cBEEconInterface::instance->bIsActive = false;
    cBEAggressionInterface::instance->bIsActive = false;
    cBERewardInterface::instance->bIsActive = false;
}
#endif

INCLUDE_ASM("be/bestate", onEnter__16cBEPostRaceState);
#ifdef SKIP_ASM
// The back end enters this state: every interface it serves is switched on.
void cBEPostRaceState::onEnter()
{
    cBENewPlayerInterface::instance->bIsActive = true;
    cBECharacterInterface::instance->bIsActive = true;
    cBEStatInterface::instance->bIsActive = true;
    cBEOptionInterface::instance->bIsActive = true;
    cBESaveInterface::instance->bIsActive = true;
    cBENetworkInterface::instance->bIsActive = true;
    cBEScoreInterface::instance->bIsActive = true;
    cBEBAGTInterface::instance->bIsActive = true;
    cBEEconInterface::instance->bIsActive = true;
    cBEAggressionInterface::instance->bIsActive = true;
    cBERewardInterface::instance->bIsActive = true;
}
#endif

INCLUDE_ASM("be/bestate", getState__15cBEPreRaceState9eBE_State);
#ifdef SKIP_ASM
cBEState* cBEPreRaceState::getState(eBE_State state)
{
    if (instance == 0) {
        instance = new ("BEPreRace", 0, 0) cBEPreRaceState;
        instance->nextState = state;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/bestate", getInterface__15cBEPreRaceState13eBE_Interface);
#ifdef SKIP_ASM
// Same switch as cBEPostRaceState::getInterface.
cBEInterface* cBEPreRaceState::getInterface(eBE_Interface kind)
{
    switch (kind) {
    case kInt_Newrace:
        return cBENewRaceInterface::getThis();
    case kInt_Newplayer:
        return cBENewPlayerInterface::getThis();
    case kInt_Character:
        return cBECharacterInterface::getThis();
    case kInt_Stat:
        return cBEStatInterface::getThis();
    case kInt_Option:
        return cBEOptionInterface::getThis();
    case kInt_Save:
        return cBESaveInterface::getThis();
    case kInt_Network:
        return cBENetworkInterface::getThis();
    case kInt_Score:
        return cBEScoreInterface::getThis();
    case kInt_Unknown9:
        return func_0014ABE0();
    case kInt_BAGT:
        return cBEBAGTInterface::getThis();
    case kInt_Economy:
        return cBEEconInterface::getThis();
    case kInt_Mission:
        return cBEMissionInterface::getThis();
    case kInt_Aggression:
        return cBEAggressionInterface::getThis();
    case kInt_Reward:
        return cBERewardInterface::getThis();
    }
    return 0;
}
#endif

INCLUDE_ASM("be/bestate", onExit__15cBEPreRaceState);
#ifdef SKIP_ASM
// The back end leaves this state: every interface it serves is switched off.
void cBEPreRaceState::onExit()
{
    cBENewRaceInterface::instance->bIsActive = false;
    cBENewPlayerInterface::instance->bIsActive = false;
    cBECharacterInterface::instance->bIsActive = false;
    cBEStatInterface::instance->bIsActive = false;
    cBEOptionInterface::instance->bIsActive = false;
    cBESaveInterface::instance->bIsActive = false;
    cBENetworkInterface::instance->bIsActive = false;
    cBEScoreInterface::instance->bIsActive = false;
    cBEBAGTInterface::instance->bIsActive = false;
    cBEEconInterface::instance->bIsActive = false;
    cBEAggressionInterface::instance->bIsActive = false;
    cBERewardInterface::instance->bIsActive = false;
}
#endif

INCLUDE_ASM("be/bestate", onEnter__15cBEPreRaceState);
#ifdef SKIP_ASM
// The back end enters this state: every interface it serves is switched on.
void cBEPreRaceState::onEnter()
{
    cBENewRaceInterface::instance->bIsActive = true;
    cBENewPlayerInterface::instance->bIsActive = true;
    cBECharacterInterface::instance->bIsActive = true;
    cBEStatInterface::instance->bIsActive = true;
    cBEOptionInterface::instance->bIsActive = true;
    cBESaveInterface::instance->bIsActive = true;
    cBENetworkInterface::instance->bIsActive = true;
    cBEScoreInterface::instance->bIsActive = true;
    cBEBAGTInterface::instance->bIsActive = true;
    cBEEconInterface::instance->bIsActive = true;
    cBEAggressionInterface::instance->bIsActive = true;
    cBERewardInterface::instance->bIsActive = true;
}
#endif
