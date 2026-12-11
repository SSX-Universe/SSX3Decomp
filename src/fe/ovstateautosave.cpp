// PSP fe/ovstateautosave.cpp: cOVState_AUTOSAVE. Its deferred destructor and the header copies after it are
// inline/ovstateautosave_222218.
#include "common.h"
#include "fe/ovstateautosave.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithread.h"
#include "bx/hashname.h"
#include "main/memcard.h"
#include "main/ssxapp.h"
#include "ui/uithing.h"
#include "ui/uitext.h"
#include "fe/festatetitle.h"
#include "fe/festatelodge.h"
#include "main/game.h"
#include "main/loadscreens.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "bx/memman.h"
#include "ui/uistatestack.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2770[] = "exclam";
#endif

INCLUDE_ASM("fe/ovstateautosave", __17cOVState_AUTOSAVEP9cUIEnginei);
#ifdef SKIP_ASM
cOVState_AUTOSAVE::cOVState_AUTOSAVE(cUIEngine* engine, int parentScreen) : cFEMemCard(engine, 0)
{
    setHashName(0x25); // retail stores the number, not a hash
    mAutoSaveOn = true;
    mSlot = 0;
    mLastProcessState = false;
    mParentScreen = parentScreen;
}
#endif

INCLUDE_ASM("fe/ovstateautosave", onCreateScreen__17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
void cOVState_AUTOSAVE::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("122Autosave"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstateautosave", onUpdate__17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
// Starts the profile autosave, then gives it up if the selected card can't take it.
void cOVState_AUTOSAVE::onUpdate()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (mState == 1 && !mIsProcessing) {
        manager->writeSetFileType(kMCFileType_Profile, 0);
        mState = 3;
        mIsProcessing = true;
        mIsSavePressed = true;
        mIsOverwriteOK = true;
    } else if (mState == 3) {
        if (!manager->mDevices[manager->mSelectedDevice].bPluggedIn || !manager->mDevices[manager->mSelectedDevice].bValid
            || !manager->mDevices[manager->mSelectedDevice].bFormatted) {
            mIsCancelPressed = true;
            mState = 6;
            mIsSavePressed = false;
            mIsProcessing = false;
        }
    }
    cFEMemCard::onUpdate();
}
#endif

INCLUDE_ASM("fe/ovstateautosave", onInputBegin__17cOVState_AUTOSAVEP8cUIInput);
#ifdef SKIP_ASM
bool cOVState_AUTOSAVE::onInputBegin(cUIInput* input)
{
    return false;
}
#endif

INCLUDE_ASM("fe/ovstateautosave", displayStatus__17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
// In states 0 and 6 the autosave text is hidden; otherwise it's shown.
void cOVState_AUTOSAVE::displayStatus()
{
    if (mState != 0 && mState != 6) {
        displayOn();
    } else {
        mpScreen->getObjectByHashName(GetHashValue32("autosave_text"))->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/ovstateautosave", displayOn__17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
// While the card is busy saving, pulses the warning icon and shows the autosaving text; otherwise hides them.
void cOVState_AUTOSAVE::displayOn()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (mIsProcessing == mLastProcessState) {
        return;
    }
    mLastProcessState = mIsProcessing;
    cUIThing* icon = mpScreen->getObjectByHashName(GetHashValue32("exclam"));
    if (icon == 0) {
        return;
    }
    if (mIsProcessing && !manager->isManagerDone() && mState != 6) {
        cUIAnimation* anim = getEngine()->getAnimBank()->getAnimationByHashName(GetHashValue32("@pulsingicon"));
        if (anim) {
            icon->playAnimation(anim, 9, 0, false);
        }
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("autosave_text")));
        text->setVisible(true);
        text->setUnicodeStringByID(GetHashValue32("kT_MEMAutosaving"));
    } else {
        icon->deleteAnimation();
        mpScreen->getObjectByHashName(GetHashValue32("autosave_text"))->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/ovstateautosave", updateDone__17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
void cOVState_AUTOSAVE::updateDone()
{
    if (!mIsDone) {
        getEngine()->getStateStack()->popToStateInclusive();
    }
    mIsDone = true;
}
#endif

INCLUDE_ASM("fe/ovstateautosave", onDestroyScreen__17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
// Goes where the autosave was started from: 1 leaves the game, 6 the title screen, 7 the lodge, and 0 starts
// the halfpipe event at the last hub.
void cOVState_AUTOSAVE::onDestroyScreen()
{
    cFEMemCard::onDestroyScreen();
    if (mParentScreen == 1) {
        SSXApp->getGame()->exit(false);
    } else if (mParentScreen == 6) {
        cFEStateTitle* title = new ("cFEStateTitle", 0, 0) cFEStateTitle(getEngine());
        getEngine()->getStateStack()->push(title);
    } else if (mParentScreen == 7) {
        cFEStateLodge* lodge = new ("cFEStateLodge", 0, 0) cFEStateLodge(getEngine());
        getEngine()->getStateStack()->push(lodge);
    } else if (mParentScreen == 0) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        race->setGameMode(kGAMEMODE_FREERIDE);
        race->setGameEvent(kGAMEEVENT_FREERIDE);
        race->setLocationID(players->getLastHub(0));
        race->submit();
        SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
    }
}
#endif
