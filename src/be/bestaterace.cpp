#include "common.h"
#include "bx/memman.h"
#include "be/bestaterace.h"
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
#include "replay/frameptr.h"
#include "fe/felocale.h"
#include "main/ssxapp.h"
#include "replay/frameptr.h"

INCLUDE_ASM("be/bestaterace", getState__12cBERaceState9eBE_State);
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

INCLUDE_ASM("be/bestaterace", getInterface__12cBERaceState13eBE_Interface);
#ifdef SKIP_ASM
// The bolt interface's getThis (be/beintbolt, unnamed; see be/bestate.cpp).
cBEInterface* func_0014ABE0();

// Every interface is reachable during a race; the cases follow retail's block order (the save interface last).
cBEInterface* cBERaceState::getInterface(eBE_Interface kind)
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
    case kInt_BAGT:
        return cBEBAGTInterface::getThis();
    case kInt_Network:
        return cBENetworkInterface::getThis();
    case kInt_Score:
        return cBEScoreInterface::getThis();
    case kInt_Unknown9:
        return func_0014ABE0();
    case kInt_Mission:
        return cBEMissionInterface::getThis();
    case kInt_Economy:
        return cBEEconInterface::getThis();
    case kInt_Aggression:
        return cBEAggressionInterface::getThis();
    case kInt_Reward:
        return cBERewardInterface::getThis();
    case kInt_Save:
        return cBESaveInterface::getThis();
    }
    return 0;
}
#endif

INCLUDE_ASM("be/bestaterace", onExit__12cBERaceState);
#ifdef SKIP_ASM
// Deactivates the back end interfaces when the race is left.
void cBERaceState::onExit()
{
    cBEOptionInterface::instance->bIsActive = false;
    cBEScoreInterface::instance->bIsActive = false;
    D_004A11C8->bIsActive = false;
    cBENewPlayerInterface::instance->bIsActive = false;
    cBENewRaceInterface::instance->bIsActive = false;
    cBEMissionInterface::instance->bIsActive = false;
    cBEEconInterface::instance->bIsActive = false;
    cBEAggressionInterface::instance->bIsActive = false;
    cBERewardInterface::instance->bIsActive = false;
    cBESaveInterface::instance->bIsActive = false;
}
#endif

INCLUDE_ASM("be/bestaterace", onEnter__12cBERaceState);
#ifdef SKIP_ASM
void cBERaceState::onEnter()
{
    cBEOptionInterface::instance->bIsActive = true;
    cBEScoreInterface::instance->bIsActive = true;
    D_004A11C8->bIsActive = true;
    cBEMissionInterface::instance->bIsActive = true;
    cBEEconInterface::instance->bIsActive = true;
    cBEAggressionInterface::instance->bIsActive = true;
    cBERewardInterface::instance->bIsActive = true;
    cBESaveInterface::instance->bIsActive = true;
}
#endif
