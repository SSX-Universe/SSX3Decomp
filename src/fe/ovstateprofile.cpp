#include "common.h"
#include "fe/ovstateprofile.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "ui/uitext.h"
#include "stdio.h"
#include "main/ssxapp.h"
#include "main/memcard.h"

INCLUDE_ASM("fe/ovstateprofile", __16cOVState_PROFILEP9cUIEngineUc12tOVStateEnum);

INCLUDE_ASM("fe/ovstateprofile", onCreateScreen__16cOVState_PROFILE);
#ifdef SKIP_ASM
void cOVState_PROFILE::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("121Profilesave_pda"), 0);
    if (mpScreen)
    {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVStateManager::addPDATemplate();
    initGeneral();
    cOVState::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstateprofile", displayStatus__16cOVState_PROFILE);
#ifdef SKIP_ASM
void cOVState_PROFILE::displayStatus()
{
    if (mState != 0) {
        mIsOn = true;
    }
    if (mScreenStatus == 3) {
        displayOn();
    } else {
        displayOff();
    }
}
#endif

INCLUDE_ASM("fe/ovstateprofile", displayOff__16cOVState_PROFILE);
#ifdef SKIP_ASM
// Turns the display back on if the card is usable again; otherwise greys out the six player entries.
void cOVState_PROFILE::displayOff()
{
    if (unknownSlot42() && SSXApp->getMCManager()->mpMemCard->IsAvailable()) {
        triggerDisplayState(3);
        displayOn();
    } else {
        char name[64];
        for (int i = 1; i < 7; i++) {
            sprintf(name, "player%d", i);
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            text->setUseStaticColour(false);
            text->setStatic(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstateprofile", displayOn__16cOVState_PROFILE);

INCLUDE_ASM("fe/ovstateprofile", func_00211850);

INCLUDE_ASM("fe/ovstateprofile", func_00211970);

INCLUDE_ASM("fe/ovstateprofile", func_00211A08);

INCLUDE_ASM("fe/ovstateprofile", func_00211AA8);

INCLUDE_ASM("fe/ovstateprofile", func_00211B10);

INCLUDE_ASM("fe/ovstateprofile", func_00211B38);

INCLUDE_ASM("fe/ovstateprofile", func_00211BC8);

INCLUDE_ASM("fe/ovstateprofile", initGeneral__16cOVState_PROFILE);
#ifdef SKIP_ASM
void cOVState_PROFILE::initGeneral()
{
    char name[16];
    for (int i = 1; i < 7; i++) {
        sprintf(name, "%d", i);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        text->setAsciiString(name);
        sprintf(name, "player%d", i);
        mpScreen->getObjectByHashName(GetHashValue32(name))->setMiscData(i - 1);
    }
}
#endif

