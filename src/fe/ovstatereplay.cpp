#include "common.h"
#include "fe/ovstatereplay.h"
#include "fe/ovstatepause.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("fe/ovstatereplay", onCreateScreen__19cOVState_SAVEREPLAY);

INCLUDE_ASM("fe/ovstatereplay", onDestroyScreen__19cOVState_SAVEREPLAY);
#ifdef SKIP_ASM
// Frees the replay's save buffer if it's still held, then goes back to playing the replay.
void cOVState_SAVEREPLAY::onDestroyScreen()
{
    if (mIsReplayAlloc == true) {
        SSXApp->getGame()->getReplay()->purgeSave();
        mIsReplayAlloc = false;
    }
    cPauseState::pop();
    cFEMemCard::onDestroyScreen();
    SSXApp->getGame()->getReplay()->startReplay(0, false, false);
}
#endif

INCLUDE_ASM("fe/ovstatereplay", updateDone__19cOVState_SAVEREPLAY);
#ifdef SKIP_ASM
void cOVState_SAVEREPLAY::updateDone()
{
    if (!mIsDone) {
        getEngine()->getStateStack()->popToStateInclusive();
    }
    mIsDone = true;
}
#endif

INCLUDE_ASM("fe/ovstatereplay", displayStatus__19cOVState_SAVEREPLAY);

INCLUDE_ASM("fe/ovstatereplay", hideActionButtons__19cOVState_SAVEREPLAYb);
#ifdef SKIP_ASM
void cOVState_SAVEREPLAY::hideActionButtons(bool hide)
{
    if (mIsHidden != hide) {
        bool visible = !hide;
        mpScreen->getObjectByHashName(GetHashValue32("ps2x"))->setVisible(visible);
        mpScreen->getObjectByHashName(GetHashValue32("x_save"))->setVisible(visible);
        mpScreen->getObjectByHashName(GetHashValue32("o_delete"))->setVisible(visible);
        mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(visible);
        mIsHidden = hide;
    }
}
#endif

INCLUDE_ASM("fe/ovstatereplay", hideDeleteButton__19cOVState_SAVEREPLAYb);
#ifdef SKIP_ASM
void cOVState_SAVEREPLAY::hideDeleteButton(bool hide)
{
    unsigned int hash = GetHashValue32("o_delete");
    bool visible = !hide;
    mpScreen->getObjectByHashName(hash)->setVisible(visible);
    mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(visible);
    mDeleteButtonActive = visible;
}
#endif

INCLUDE_ASM("fe/ovstatereplay", hideMainButton__19cOVState_SAVEREPLAYbT1);
#ifdef SKIP_ASM
// Only the second flag is used.
void cOVState_SAVEREPLAY::hideMainButton(bool hide, bool other)
{
    unsigned int hash = GetHashValue32("ps2x");
    bool visible = !other;
    cUIThing* button = mpScreen->getObjectByHashName(hash);
    mpScreen->getObjectByHashName(GetHashValue32("x_save"))->setVisible(visible);
    mMainButtonActive = visible;
    button->setVisible(visible);
}
#endif

INCLUDE_ASM("fe/ovstatereplay", onWidgetEvent__19cOVState_SAVEREPLAYP8cUIThingUi);

INCLUDE_ASM("fe/ovstatereplay", onPopupEvent__19cOVState_SAVEREPLAYP8cUIStateUi);
#ifdef SKIP_ASM
void cOVState_SAVEREPLAY::onPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0x16 && mPopupType == 5) {
        SSXApp->getGame()->getReplay()->purgeSave();
        mIsReplayAlloc = false;
    }
    cFEMemCard::onPopupEvent(popup, event);
}
#endif

INCLUDE_ASM("fe/ovstatereplay", __20cOVState_SAVEOPTIONSP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
cOVState_SAVEOPTIONS::cOVState_SAVEOPTIONS(cUIEngine* engine, tOVStateEnum state)
    : cFEMemCard(engine, 2, state)
{
    mIsHidden = false;
}
#endif

INCLUDE_ASM("fe/ovstatereplay", onCreateScreen__20cOVState_SAVEOPTIONS);

INCLUDE_ASM("fe/ovstatereplay", onDestroyScreen__20cOVState_SAVEOPTIONS);
#ifdef SKIP_ASM
void cOVState_SAVEOPTIONS::onDestroyScreen()
{
    cFEMemCard::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/ovstatereplay", updateDone__20cOVState_SAVEOPTIONS);
#ifdef SKIP_ASM
void cOVState_SAVEOPTIONS::updateDone()
{
    if (!mIsDone) {
        getEngine()->getStateStack()->popToStateInclusive();
    }
    mIsDone = true;
}
#endif

INCLUDE_ASM("fe/ovstatereplay", displayStatus__20cOVState_SAVEOPTIONS);

INCLUDE_ASM("fe/ovstatereplay", hideActionButtons__20cOVState_SAVEOPTIONSb);
#ifdef SKIP_ASM
void cOVState_SAVEOPTIONS::hideActionButtons(bool hide)
{
    if (mIsHidden != hide) {
        bool visible = !hide;
        mpScreen->getObjectByHashName(GetHashValue32("ps2x"))->setVisible(visible);
        mpScreen->getObjectByHashName(GetHashValue32("x_save"))->setVisible(visible);
        mpScreen->getObjectByHashName(GetHashValue32("o_delete"))->setVisible(visible);
        mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(visible);
        mIsHidden = hide;
    }
}
#endif

INCLUDE_ASM("fe/ovstatereplay", hideDeleteButton__20cOVState_SAVEOPTIONSb);
#ifdef SKIP_ASM
void cOVState_SAVEOPTIONS::hideDeleteButton(bool hide)
{
    unsigned int hash = GetHashValue32("o_delete");
    bool visible = !hide;
    mpScreen->getObjectByHashName(hash)->setVisible(visible);
    mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(visible);
    mDeleteButtonActive = visible;
}
#endif

INCLUDE_ASM("fe/ovstatereplay", hideMainButton__20cOVState_SAVEOPTIONSbT1);
#ifdef SKIP_ASM
// Only the second flag is used.
void cOVState_SAVEOPTIONS::hideMainButton(bool hide, bool other)
{
    unsigned int hash = GetHashValue32("ps2x");
    bool visible = !other;
    cUIThing* button = mpScreen->getObjectByHashName(hash);
    mpScreen->getObjectByHashName(GetHashValue32("x_save"))->setVisible(visible);
    mMainButtonActive = visible;
    button->setVisible(visible);
}
#endif

INCLUDE_ASM("fe/ovstatereplay", onWidgetEvent__20cOVState_SAVEOPTIONSP8cUIThingUi);
