#include "common.h"
#include "fe/ovstatemission.h"
#include "bx/hashname.h"
#include "ui/uithing.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uitext.h"
#include "be/be.h"
#include "be/beintmission.h"
#include "wscript/wscriptman.h"
#include "main/game.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A23F0[] = "ObjText";
char D_004A23F8[] = "info";
#endif

INCLUDE_ASM("fe/ovstatemission", onCreateScreen__27cOVState_BIGCHALLENGE_START);
#ifdef SKIP_ASM
void cOVState_BIGCHALLENGE_START::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("63bc_start"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatemission", onGainTransition__27cOVState_BIGCHALLENGE_STARTb);
#ifdef SKIP_ASM
bool cOVState_BIGCHALLENGE_START::onGainTransition(bool bFirstTime)
{
    if (bFirstTime) {
        cBEMissionInterface* missionInterface =
            static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("chalname")));
        if (text) {
            text->setUnicodeString(missionInterface->getMissionName(mMissionId));
        }
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("ObjText")));
        if (text) {
            text->setUnicodeStringWrap(missionInterface->getMissionLongDesc(mMissionId));
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatemission", onWidgetCreate__27cOVState_BIGCHALLENGE_STARTP8cUIThing);
#ifdef SKIP_ASM
// Tags the yes and no buttons so the menu can tell them apart.
void cOVState_BIGCHALLENGE_START::onWidgetCreate(cUIThing* pWidget)
{
    if (pWidget->getHashName() == GetHashValue32("yes")) {
        pWidget->setMiscData(0);
    } else if (pWidget->getHashName() == GetHashValue32("no")) {
        pWidget->setMiscData(1);
    }
}
#endif

INCLUDE_ASM("fe/ovstatemission", getChallengeData__27cOVState_BIGCHALLENGE_START);
#ifdef SKIP_ASM
// The queued big challenge if the front end queued one, else the mission running now.
void cOVState_BIGCHALLENGE_START::getChallengeData()
{
    tMissionMenuQueueEntry* e = cWScriptMan::TheWScriptMan->MissionMenuQueue.getNextEntry();
    if (e) {
        mMissionId = e->MissionId;
    } else {
        mMissionId = cWScriptMan::TheWScriptMan->LocalMissionId;
    }
}
#endif

INCLUDE_ASM("fe/ovstatemission", onWidgetMenu__27cOVState_BIGCHALLENGE_STARTP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_BIGCHALLENGE_START::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    if (Event == cUIMenu::kONNEXT) {
        return cUIThing::kDODEFAULT;
    }
    return cUIThing::kDONOTHING;
}
#endif

INCLUDE_ASM("fe/ovstatemission", onWidgetEvent__27cOVState_BIGCHALLENGE_STARTP8cUIThingUi);
#ifdef SKIP_ASM
// Yes (misc data 0) starts or restarts the challenge; no, or backing out, cancels it. Both leave the menu.
void cOVState_BIGCHALLENGE_START::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget) {
        switch (Event) {
        case cUIState::kONNEXT:
            if (pWidget->getMiscData() == 0) {
                if (cWScriptMan::TheWScriptMan->isLocalMissionActive()) {
                    cWScriptMan::TheWScriptMan->restartLocalMission();
                } else {
                    cWScriptMan::TheWScriptMan->setLocalMissionId(mMissionId);
                    cWScriptMan::TheWScriptMan->startLocalMission();
                }
                cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
                cPauseState::pop();
                cAudioInterface::bxAudio()->SetBigChallengeStarting();
                break;
            }
        case cUIState::kONPREV:
            cWScriptMan::TheWScriptMan->setLocalMissionId(mMissionId);
            cWScriptMan::TheWScriptMan->cancelLocalMission();
            cOVStateManager::setStatus(kOVSTATUS_PURGENORMAL);
            cPauseState::pop();
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstatemission", onCreateScreen__26cOVState_BIGCHALLENGE_FAIL);
#ifdef SKIP_ASM
void cOVState_BIGCHALLENGE_FAIL::onCreateScreen()
{
    mHashName = GetHashValue32("90bc_fail");
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("90bc_fail"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatemission", getChallengeData__26cOVState_BIGCHALLENGE_FAIL);
#ifdef SKIP_ASM
// The failed mission is the next one the front end queued (no check for an empty queue, unlike START).
void cOVState_BIGCHALLENGE_FAIL::getChallengeData()
{
    mMissionId = cWScriptMan::TheWScriptMan->MissionMenuQueue.getNextEntry()->MissionId;
}
#endif

INCLUDE_ASM("fe/ovstatemission", onWidgetCreate__26cOVState_BIGCHALLENGE_FAILP8cUIThing);
#ifdef SKIP_ASM
void cOVState_BIGCHALLENGE_FAIL::onWidgetCreate(cUIThing* pWidget)
{
    if (pWidget->getHashName() == GetHashValue32("yes")) {
        pWidget->setMiscData(0);
    } else if (pWidget->getHashName() == GetHashValue32("no")) {
        pWidget->setMiscData(1);
    } else if (pWidget->getHashName() == GetHashValue32("info")) {
        pWidget->setMiscData(2);
    }
}
#endif

INCLUDE_ASM("fe/ovstatemission", onWidgetMenu__26cOVState_BIGCHALLENGE_FAILP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_BIGCHALLENGE_FAIL::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    if (Event == cUIMenu::kONNEXT) {
        return cUIThing::kDODEFAULT;
    }
    return cUIThing::kDONOTHING;
}
#endif

INCLUDE_ASM("fe/ovstatemission", onWidgetEvent__26cOVState_BIGCHALLENGE_FAILP8cUIThingUi);
#ifdef SKIP_ASM
// Yes (0) retries the challenge, info (2) opens its overlay; no (1) or backing out cancels it.
void cOVState_BIGCHALLENGE_FAIL::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget) {
        switch (Event) {
        case cUIState::kONNEXT: {
            unsigned int choice = pWidget->getMiscData();
            if (choice == 0) {
                cWScriptMan::TheWScriptMan->setLocalMissionId(mMissionId);
                cWScriptMan::TheWScriptMan->restartLocalMission();
                getEngine()->getStateStack()->pop(1);
                cPauseState::pop();
                cAudioInterface::bxAudio()->SetBigChallengeStarting();
                break;
            }
            if (choice == 2) {
                cOVStateManager::triggerOverlay(kOVSTATE_BIGCHALLENGE_START);
                break;
            }
            cWScriptMan::TheWScriptMan->cancelLocalMission();
            getEngine()->getStateStack()->pop(1);
            cPauseState::pop();
            break;
        }
        case cUIState::kONPREV: {
            int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            cWScriptMan::TheWScriptMan->cancelLocalMission();
            getEngine()->getStateStack()->pop(1);
            cPauseState::pop();
            break;
        }
        }
    }
}
#endif

INCLUDE_RODATA("fe/ovstatemission", D_0046F4E0);

INCLUDE_RODATA("fe/ovstatemission", D_0046F4F0);

INCLUDE_RODATA("fe/ovstatemission", D_0046F500);

