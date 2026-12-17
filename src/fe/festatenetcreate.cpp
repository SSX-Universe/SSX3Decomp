#include "common.h"
#include "ustr.h"
#include "bx/memman.h"
#include <stdio.h>
#include <string.h>
#include "fe/festatenetcreate.h"
#include "fe/fepopup.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithread.h"
#include "ui/uitext.h"
#include "ui/uilistbox.h"
#include "bx/hashname.h"
#include "network/gamecomm.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "online/lobbyman.h"
#include "fe/fereal.h"
#include "ui/uithing.h"
#include "ui/uimenu.h"
#include "ui/uipair.h"
#include "fe/fefullkeyboard.h"
#include "fe/festatenethelppopup.h"
#include "fe/festatenetaccount.h"
#include "fe/festatenetconfig.h"
#include "online/sharedloginman.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include "util/bxustr.h"
#include "render/font.h"
#include "util/menu.h"

// What the lobby sends back for a new persona (no source name; also declared in festatenetaccount.cpp).
struct tPersonaReply {
    /* 0x0 */ int Unknown00; // an event code, passed on to the base
    /* 0x4 */ char Unknown04[0x4];
    /* 0x8 */ unsigned int Unknown08; // a four-character code
    /* 0xC */ int Unknown0C;           // an age, for 'tooy'
};

INCLUDE_RODATA("fe/festatenetcreate", D_004644A8);

INCLUDE_RODATA("fe/festatenetcreate", D_004644C0);

INCLUDE_RODATA("fe/festatenetcreate", D_004644D8);

INCLUDE_RODATA("fe/festatenetcreate", D_004644F0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464508);

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1BD8[] = "LBMonth";
char D_004A1BE0[] = "LBDay";
char D_004A1BE8[] = "LBYear";
char D_004A1BF0[] = "3inroom";
char D_004A1BF8[] = "%s %S";
#endif

INCLUDE_ASM("fe/festatenetcreate", showCardError__21cFEStateNetAccountMemi);
#ifdef SKIP_ASM
// The card error popup of the account memory-card step: the message and Retry/Continue options for each error.
void cFEStateNetAccountMem::showCardError(int result)
{
    unsigned short slot[0x10];
    unsigned short* message = 0;
    unsigned int option1 = 0;
    bool showCardRemoved = true;
    unsigned int option0 = GetHashValue32("kT_BTNOK");
    usprintf(slot, "%d", 1);
    switch (result) {
    case 2:
        if (UnknownB04 == 0) {
            if (sharedLoginIsUnformatted(SharedLoginMan)) {
                sprintf(mPopupMessage,
                        SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVNotFormattedPS2")), slot);
            } else {
                buildNoCardMessage();
            }
        } else {
            buildCardFailedMessage();
        }
        showCardRemoved = false;
        option0 = GetHashValue32("kT_MEMOVRetry");
        option1 = GetHashValue32("kT_CMNContinue");
        message = mPopupMessage;
        break;
    case 3:
        sprintf(mPopupMessage, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOnlineTooBigPS2")), slot,
                0x11);
        showCardRemoved = false;
        option0 = GetHashValue32("kT_MEMOVRetry");
        option1 = GetHashValue32("kT_CMNContinue");
        message = mPopupMessage;
        break;
    case 5:
        if (mCardStep == 3) {
            showCardRemoved = false;
            const unsigned short* login =
                SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_POPUPCMNEABigLogin"));
            const unsigned short* format =
                SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOnlineCorruptPS2"));
            sprintf(mPopupMessage, format, login, slot);
        } else {
            buildCardFailedMessage();
        }
        option0 = GetHashValue32("kT_MEMOVRetry");
        option1 = GetHashValue32("kT_CMNContinue");
        message = mPopupMessage;
        break;
    case 1:
    case 4:
    case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24:
        buildCardFailedMessage();
        option0 = GetHashValue32("kT_MEMOVRetry");
        option1 = GetHashValue32("kT_CMNContinue");
        message = mPopupMessage;
        break;
    case 0: {
        bool failed = SharedLoginMan->State == 0x16;
        if (failed) {
            if (sharedLoginIsAvailable(SharedLoginMan)) {
                sprintf(mPopupMessage,
                        SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVNotDetectedPS2")), slot);
            } else {
                sprintf(mPopupMessage, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFEFormatFailed")),
                        slot);
            }
            option0 = GetHashValue32("kT_MEMOVRetry");
            option1 = GetHashValue32("kT_CMNContinue");
            message = mPopupMessage;
        }
        break;
    }
    }
    if (showCardRemoved && Unknown6D8) {
        sprintf(mPopupMessage, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_POPUPCMNCardRemoved")), slot);
        option0 = GetHashValue32("kT_MEMOVRetry");
        option1 = GetHashValue32("kT_CMNContinue");
        message = mPopupMessage;
    }
    int defaultOption = -1;
    if (option1 == 0) {
        defaultOption = 0;
    }
    if (mCardStep == 0x17) {
        option1 = 0;
        option0 = GetHashValue32("kT_CMNContinue");
    }
    showCardPopup(defaultOption, 0, option0, option1, 0, message);
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_00464588);

INCLUDE_ASM("fe/festatenetcreate", buildNoCardMessage__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
// The format goes in a local so the destination's address is taken after the lookup, as in retail.
void cFEStateNetAccountMem::buildNoCardMessage()
{
    unsigned short slot[0x10];
    usprintf(slot, "%d", 1);
    switch (mCardStep) {
    case 3:
    case 0x17: {
        const unsigned short* login =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_POPUPCMNEABigLogin"));
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFENotDetectedFile"));
        sprintf(mPopupMessage, format, 1, login);
        break;
    }
    case 9:
    case 0xF:
    case 0x11: {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFENotDetectedSize"));
        sprintf(mPopupMessage, format, 1, 0x11);
        break;
    }
    case 0x1C: {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVNotDetectedPS2"));
        sprintf(mPopupMessage, format, slot);
        break;
    }
    }
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_00464608);

INCLUDE_RODATA("fe/festatenetcreate", D_00464628);

INCLUDE_RODATA("fe/festatenetcreate", D_00464640);

INCLUDE_ASM("fe/festatenetcreate", buildCardFailedMessage__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::buildCardFailedMessage()
{
    unsigned short slot[0x10];
    usprintf(slot, "%d", 1);
    switch (mCardStep) {
    case 3: {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVLoadFailedPS2NGC"));
        sprintf(mPopupMessage, format, slot);
        break;
    }
    case 9:
    case 0x11:
    case 0x1C: {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVSaveFailed"));
        sprintf(mPopupMessage, format, slot);
        break;
    }
    case 0x17: {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVDeleteFailedError"));
        sprintf(mPopupMessage, format, slot);
        break;
    }
    case 0xF: {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFEFormatFailed"));
        sprintf(mPopupMessage, format, slot);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onPopupEvent__21cFEStateNetAccountMemP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (mCardStep) {
    case 7:
    case 0xD:
    case 0x15:
    case 0x19:
        switch (event) {
        case 0xF:
            cFEStateNet::onPopupEvent(popup, 0xF);
            if (sharedLoginIsAvailable(SharedLoginMan)) {
                Unknown6D4 = 2;
                setStep(getStepForOption(mCardStep));
            } else if (Unknown6D8) {
                Unknown6D4 = 6;
                setStep(getStepForOption(mCardStep));
            } else if (popup->getMiscData()) {
                setStep(popup->getMiscData());
            }
            break;
        case 0x10:
        case 0x14:
            cFEStateNet::onPopupEvent(popup, event);
            if (mCardStep == 0x19 || mCardStep == 0xD || mCardStep == 7) {
                mPopupCloseEvent = 0x11;
            } else {
                mPopupCloseEvent = 0x10;
            }
            break;
        case 0x16:
            cFEStateNet::onPopupEvent(popup, 0x16);
            mpParentState->onPopupEvent(this, mPopupCloseEvent);
            break;
        default:
            cFEStateNet::onPopupEvent(popup, event);
            break;
        }
        break;
    case 3:
        switch (event) {
        case 0xF:
            cFEStateNet::onPopupEvent(popup, 0xF);
            if (miMiscData) {
                mPopupCloseEvent = 0;
                Unknown6D4 = 0;
                Unknown6D8 = 0;
                setStep(UnknownB0C);
            } else {
                mPopupCloseEvent = 0x10;
            }
            break;
        case 0x10:
        case 0x14:
            cFEStateNet::onPopupEvent(popup, event);
            mPopupCloseEvent = 0xF;
            break;
        case 0x16:
            cFEStateNet::onPopupEvent(popup, 0x16);
            if (mPopupCloseEvent) {
                mpParentState->onPopupEvent(this, mPopupCloseEvent);
            }
            break;
        default:
            cFEStateNet::onPopupEvent(popup, event);
            break;
        }
        break;
    case 9:
    case 0xF:
    case 0x11:
    case 0x1C:
        switch (event) {
        case 0xF:
            cFEStateNet::onPopupEvent(popup, 0xF);
            mPopupCloseEvent = 0x11;
            break;
        case 0x10:
        case 0x14:
            cFEStateNet::onPopupEvent(popup, event);
            mPopupCloseEvent = 0xF;
            break;
        case 0x16:
            cFEStateNet::onPopupEvent(popup, 0x16);
            if (mPopupCloseEvent) {
                mpParentState->onPopupEvent(this, mPopupCloseEvent);
            }
            break;
        default:
            cFEStateNet::onPopupEvent(popup, event);
            break;
        }
        break;
    case 0x17:
        switch (event) {
        case 0xF:
            cFEStateNet::onPopupEvent(popup, 0xF);
            if (UnknownB08 == 0) {
                mPopupCloseEvent = 0x10;
            } else {
                mPopupCloseEvent = 0;
                Unknown6D4 = 0;
                Unknown6D8 = 0;
                UnknownB08 = 0;
                UnknownB0C = 0;
                setStep(0);
            }
            break;
        case 0x16:
            cFEStateNet::onPopupEvent(popup, 0x16);
            if (mPopupCloseEvent) {
                mpParentState->onPopupEvent(this, mPopupCloseEvent);
            }
            break;
        default:
            cFEStateNet::onPopupEvent(popup, event);
            break;
        }
        break;
    case 4:
    case 0xA:
    case 0x12:
    case 0x18:
    case 0x1D:
        if (event == 0x16) {
            cFEStateNet::onPopupEvent(popup, 0x16);
            mpParentState->onPopupEvent(this, 0xF);
        } else {
            cFEStateNet::onPopupEvent(popup, event);
        }
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", handleEvent__21cFEStateNetAccountMemiPv);
#ifdef SKIP_ASM
int cFEStateNetAccountMem::handleEvent(int event, void* data)
{
    return mpParentState->handleEvent(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", getStepForOption__21cFEStateNetAccountMemi);
#ifdef SKIP_ASM
int cFEStateNetAccountMem::getStepForOption(int code)
{
    switch (code) {
    case 0x19:
        return 0x1C;
    case 0xD:
        return 0xF;
    case 0x15:
        return 0x17;
    case 7:
        return 9;
    }
    return 0x1C;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", __19cFEStateCreateStep1P9cUIEnginePv);
#ifdef SKIP_ASM
cFEStateCreateStep1::cFEStateCreateStep1(cUIEngine* engine, void* unknown)
    : cFEStateNet(engine, 0), mpContinueText(0)
{
    if (unknown) {
        setHashName(0x4D);
    } else {
        setHashName(0x50);
    }
    Unknown6EC = unknown;
    CheckConnection = 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateScreen__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::onCreateScreen()
{
    if (Unknown6EC) {
        mpAccount = &LobbyMan::mLobbyMan->newaccount;
    } else {
        mpAccount = &LobbyMan::mLobbyMan->account;
    }
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("210create_step1"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cFEStateNet::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onUpdate__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onGainTransition__19cFEStateCreateStep1b);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::onGainTransition(bool first)
{
    if (first) {
        updateAccountName();
        updatePassword();
        updateConfirmPassword();
        updateEmail();
        updateShareInfoList();
        updateInformList();
        backupAccount();
        if (mpContinueText) {
            mpContinueText->setStatic(!isFormComplete());
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetCreate__19cFEStateCreateStep1P8cUIThing);
#ifdef SKIP_ASM
void cFEStateCreateStep1::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("TextTitle")) {
        if (!Unknown6EC) {
            static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_TITLEEditAccount"));
        }
    } else if (widget->getHashName() == GetHashValue32("StaticAccountName")
               || widget->getHashName() == GetHashValue32("EnterAccountName")) {
        if (!Unknown6EC) {
            static_cast<cUIText*>(widget)->setUseStaticColour(true);
            widget->setStatic(true);
        }
    } else if (widget->getHashName() == GetHashValue32("LBInformYesNo")
               || widget->getHashName() == GetHashValue32("LBShareInfoYesNo")) {
        fillYesNoList(static_cast<cUIListBox*>(widget), 1);
    } else if (widget->getHashName() == GetHashValue32("StaticContinue")) {
        if (Unknown6EC) {
            static_cast<cUIText*>(widget)->setUseStaticColour(true);
            widget->setStatic(true);
        } else {
            static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_CMNSubmit"));
        }
        mpContinueText = widget;
    }
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_00464740);

INCLUDE_RODATA("fe/festatenetcreate", D_00464750);

INCLUDE_RODATA("fe/festatenetcreate", D_00464768);

INCLUDE_RODATA("fe/festatenetcreate", D_00464780);

INCLUDE_RODATA("fe/festatenetcreate", D_00464790);

INCLUDE_RODATA("fe/festatenetcreate", D_004647A8);

INCLUDE_RODATA("fe/festatenetcreate", D_004647B8);

INCLUDE_RODATA("fe/festatenetcreate", D_004647D0);

INCLUDE_RODATA("fe/festatenetcreate", D_004647E0);

INCLUDE_RODATA("fe/festatenetcreate", D_004647F8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464810);

INCLUDE_RODATA("fe/festatenetcreate", D_00464828);

INCLUDE_RODATA("fe/festatenetcreate", D_00464838);

INCLUDE_RODATA("fe/festatenetcreate", D_00464848);

INCLUDE_RODATA("fe/festatenetcreate", D_00464860);

INCLUDE_ASM("fe/festatenetcreate", onWidgetEvent__19cFEStateCreateStep1P8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateCreateStep1::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONCHANGE:
        if (widget->getHashName() == GetHashValue32("LBInformYesNo") && widget) {
            mpAccount->Inform = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData()) == 1;
        }
        if (widget->getHashName() == GetHashValue32("LBShareInfoYesNo") && widget) {
            mpAccount->ShareInfo = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData()) == 1;
        }
        break;
    case cUIState::kONNEXT:
        if (widget->getHashName() == GetHashValue32("StaticAccountName")) {
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterAccountName")));
            if (text) {
                openKeyboard(text, GetHashValue32("kT_210AccountName"), mpAccount->Name, false, 10, 0x10);
                static_cast<cKeyboardPopup*>(KeyboardPopup)->mbDisableForFirst = true;
                static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
                static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            }
        } else if (widget->getHashName() == GetHashValue32("StaticPassword")) {
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterPassword")));
            if (text) {
                openKeyboard(text, GetHashValue32("kT_210Password"), mpAccount->Password, true, 11, 0x10);
                static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            }
        } else if (widget->getHashName() == GetHashValue32("StaticConfirmPassword")) {
            cUIText* text
                = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterConfirmPassword")));
            if (text) {
                openKeyboard(text, GetHashValue32("kT_210ConfirmPassword"), mpAccount->ConfirmPassword, true, 12, 0x10);
                static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            }
        } else if (widget->getHashName() == GetHashValue32("StaticEmail")) {
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterEmail")));
            if (text) {
                openKeyboard(text, GetHashValue32("kT_210EmailAddress"), mpAccount->Mail, false, 13, 0x32);
                static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            }
        } else if (widget->getHashName() == GetHashValue32("StaticContinue")) {
            if (validateFields()) {
                if (Unknown6EC) {
                    gotoState(new ("cFEStateCreateStep2", 0, 0) cFEStateCreateStep2(mpEngine));
                } else {
                    submitChanges();
                }
            }
        }
        break;
    case cUIState::kONPREV:
        if (Unknown6EC) {
            cFEStateNetAccountMem* account
                = new ("cFEStateNetAccountMem", 0, 0) cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
            account->miMiscData = 0x832;
            mpScreen->getEngine()->getStateStack()->pushPopup(account);
        } else {
            copyFieldsToAccount();
            gotoState(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        }
        break;
    case cUIState::kONKEYBOARDEND:
        takeKeyboardText();
        if (mpContinueText) {
            mpContinueText->setStatic(!isFormComplete());
        }
        break;
    case cUIState::kONMISC: {
        cFEStateOnlineAgreement* agreement = new ("cFEStateOnlineAgreement", 0x100, 0) cFEStateOnlineAgreement(mpEngine);
        if (Unknown6EC) {
            agreement->miMiscData = 0x14;
        } else {
            agreement->miMiscData = 0x15;
        }
        gotoState(agreement);
        break;
    }
    case cUIState::kONKEYBOARDCANCEL:
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", setupHelp__19cFEStateCreateStep1P8cUIState);
#ifdef SKIP_ASM
void cFEStateCreateStep1::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(5);
    help->muiScreenName = GetHashValue32("kT_HELP211CreateNewAccount");
    help->setDescription(0, GetHashValue32("kT_HELP211UniqueName"));
    help->setDescription(1, GetHashValue32("kT_HELP211Password"));
    help->setDescription(2, GetHashValue32("kT_HELP211ValidEmail"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), cFEStateNetHelpPopup::eHelpObjectType_HArrows);
    help->setOption(2, GetHashValue32("kT_HELPCmnSelectHighlight"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
    help->setOption(4, GetHashValue32("kT_HELPCmnMembershipAgreement"), cFEStateNetHelpPopup::eHelpObjectType_Circle);
    help->muiBottomText = GetHashValue32("kT_HELP211Note");
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onSaveAccountPopupEvent__19cFEStateCreateStep1P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep1::onSaveAccountPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF: {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cFEStateNetAccountMem* account = new ("cFEStateNetAccountMem", 0, 0)
            cFEStateNetAccountMem(mpEngine, this, 1, mpAccount->Name, mpAccount->Password);
        account->miMiscData = 0x82C;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case 0x10:
    case 0x14:
        gotoState(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_004648A8);

INCLUDE_RODATA("fe/festatenetcreate", D_004648C8);

INCLUDE_RODATA("fe/festatenetcreate", D_004648E0);

INCLUDE_RODATA("fe/festatenetcreate", D_004648F8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464910);

INCLUDE_RODATA("fe/festatenetcreate", D_00464930);

INCLUDE_ASM("fe/festatenetcreate", onAccountMemPopupEvent__19cFEStateCreateStep1P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep1::onAccountMemPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x10:
    case 0x14:
        Unknown6E8 = 0;
        cFEStateNet::onPopupEvent(popup, event);
        break;
    case 0x11:
        Unknown6E8 = 1;
        cFEStateNet::onPopupEvent(popup, event);
        break;
    case 0x16:
        if (Unknown6E8) {
            cFEStateNet::onPopupEvent(popup, event);
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_2Option);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP204SaveAccount"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
            popup->info.miMiscData = 0x81E;
            popup->info.setDefaultOption(0);
            popup->info.setReceivePrevCommand(false);
            showPopup(popup);
        } else {
            gotoState(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        }
        Unknown6E8 = 0;
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onPopupEvent__19cFEStateCreateStep1P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep1::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x81E:
        onSaveAccountPopupEvent(popup, event);
        break;
    case 0x82C:
        onAccountMemPopupEvent(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onNetEvent__19cFEStateCreateStep1iPv);
#ifdef SKIP_ASM
// Event 0xCE asks whether to save the account.
int cFEStateCreateStep1::onNetEvent(int event, void* data)
{
    if (event == 0xCE) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_2Option);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP204SaveAccount"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        popup->info.miMiscData = 0x81E;
        popup->info.setDefaultOption(0);
        popup->info.setReceivePrevCommand(false);
        showPopup(popup);
        return -1;
    }
    return cFEStateNet::onNetEvent(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", isFormComplete__19cFEStateCreateStep1);
#ifdef SKIP_ASM
// Whether a string is not empty (inline, as in retail).
static inline bool hasText(cBXString& s)
{
    return s.length() != 0;
}

// True when the account form's name, password, confirmation and e-mail are all filled in (DevvyDont's form).
bool cFEStateCreateStep1::isFormComplete()
{
    tNetAccount* account = mpAccount;
    bool ok = true;
    ok = ok && hasText(account->Name);
    ok = ok && hasText(account->Password);
    ok = ok && hasText(account->ConfirmPassword);
    ok = ok && hasText(account->Mail);
    return ok;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateAccountName__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::updateAccountName()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterAccountName")));
    if (text) {
        text->setAsciiString(mpAccount->Name);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updatePassword__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::updatePassword()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterPassword")));
    if (text) {
        maskPassword(mpAccount->Password);
        text->setAsciiString(MaskedText);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateConfirmPassword__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::updateConfirmPassword()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterConfirmPassword")));
    if (text) {
        maskPassword(mpAccount->ConfirmPassword);
        text->setAsciiString(MaskedText);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateEmail__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::updateEmail()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterEmail")));
    if (text && mpAccount->Mail.length()) {
        setClippedText(text, mpAccount->Mail);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateInformList__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::updateInformList()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBInformYesNo")));
    if (list) {
        unsigned char index = 0;
        list->getEntryByData(reinterpret_cast<void*>(static_cast<int>(mpAccount->Inform != 0)), &index);
        list->setCurrentEntryByIndex(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateShareInfoList__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::updateShareInfoList()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBShareInfoYesNo")));
    if (list) {
        unsigned char index = 0;
        list->getEntryByData(reinterpret_cast<void*>(static_cast<int>(mpAccount->ShareInfo != 0)), &index);
        list->setCurrentEntryByIndex(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", takeKeyboardText__19cFEStateCreateStep1);
#ifdef SKIP_ASM
// Takes the keyboard popup's text for the field it was opened for.
void cFEStateCreateStep1::takeKeyboardText()
{
    switch (KeyboardPopup->miMiscData) {
    case 0xB: // password
        if (KeyboardTarget) {
            maskPassword(static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString);
            KeyboardTarget->setAsciiString(MaskedText);
        }
        mpAccount->Password = static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString;
        break;
    case 0xC: // password, again
        if (KeyboardTarget) {
            maskPassword(static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString);
            KeyboardTarget->setAsciiString(MaskedText);
        }
        mpAccount->ConfirmPassword = static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString;
        break;
    case 0xA: // account name
        if (KeyboardTarget) {
            KeyboardTarget->setAsciiString(static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString);
        }
        mpAccount->Name = static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString;
        break;
    case 0xD: // e-mail
        mpAccount->Mail = static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString;
        if (mpAccount->Mail.length()) {
            setClippedText(KeyboardTarget, mpAccount->Mail);
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", setClippedText__19cFEStateCreateStep1P7cUITextPCc);
#ifdef SKIP_ASM
// The retail "%s %S" (unnamed; addressed without $gp).
extern char D_004A1BF8[];
// Defined in util/bxustr.cpp.
void usprintf(unsigned short* s, const char* fmt, ...);

// The retail "..." (unnamed; addressed without $gp, so it is not a literal here).
extern const char D_004A1BD0[];

// Shows the string in the text widget, cut short with "..." if it doesn't fit.
void cFEStateCreateStep1::setClippedText(cUIText* text, const char* string)
{
    bool truncated = false;
    t3Vector scale;
    text->getScale(scale);
    t3Vector size;
    text->getSize(size);
    cFont* font = text->getFont();
    font->setScale(scale.Vector.X, scale.Vector.Y);
    int index = strlen(string) - 1;
    char buffer[80];
    strcpy(buffer, string);
    tRect rect;
    tRect dotsRect;
    const char* ellipsis = D_004A1BD0;
    text->getFont()->textExtent(ellipsis, &dotsRect, false);
    text->getFont()->textExtent(buffer, &rect, false);
    while (size.Vector.X - dotsRect.W < rect.W) {
        truncated = true;
        buffer[index--] = 0;
        text->getFont()->textExtent(buffer, &rect, false);
    }
    if (truncated) {
        strcat(buffer, ellipsis);
        text->setAsciiString(buffer);
    } else {
        text->setAsciiString(string);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", validateEmail__19cFEStateCreateStep1);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::validateEmail()
{
    cPopupInfo info;
    bool valid = true;
    int length = strlen(mpAccount->Mail);
    if (length == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210EmailMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        valid = false;
    }
    if (length < 7) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210EmailLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        valid = false;
    } else if (!isEmailValid(mpAccount->Mail)) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210EmailInvalid"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        valid = false;
    }
    return valid;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", isEmailValid__19cFEStateCreateStep1PCc);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::isEmailValid(const char* email)
{
    int hasAt = 0;
    int hasDot = 0;
    int length = strlen(email);
    for (int i = 0; i < length; i++) {
        if (email[i] == '@') {
            hasAt = 1;
        } else if (email[i] == '.') {
            hasDot = 1;
        }
    }
    return hasAt && hasDot;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", validateAccountName__19cFEStateCreateStep1);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::validateAccountName()
{
    cPopupInfo info;
    bool valid = true;
    int length = strlen(mpAccount->Name);
    if (length == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210AccountNameMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        valid = false;
    } else if (length < 4 || length > 16) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210AccountNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        valid = false;
    } else if (mpAccount->Name[0] >= '1' && mpAccount->Name[0] <= '8') {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210AccountNameInvalid"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        valid = false;
    } else {
        for (int i = 0; i < length; i++) {
            char c = mpAccount->Name[i];
            if (c != ' ' && !isInRange(c, '0', '9') && !isInRange(c, 'a', 'z') && !isInRange(c, 'A', 'Z')) {
                cScreenPopup* popup = createPopup();
                popup->info.setPopupType(ePopupType_1Option);
                popup->info.setPopupMessage(GetHashValue32("kT_POPUP210AccountNameInvalid"));
                popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
                popup->info.miMiscData = 0x80D;
                showPopup(popup);
                valid = false;
                break;
            }
        }
    }
    return valid;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", isInRange__19cFEStateCreateStep1ScScSc);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::isInRange(signed char value, signed char min, signed char max)
{
    if (value <= max && value >= min) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", validatePassword__19cFEStateCreateStep1);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::validatePassword()
{
    cPopupInfo info;
    bool valid = true;
    int length = strlen(mpAccount->Password);
    if (length == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210PasswordMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        valid = false;
    } else if (length < 4 || length > 16) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210PasswordLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        valid = false;
    } else if (strcmp(mpAccount->Password, mpAccount->ConfirmPassword) != 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210PasswordMatch"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        valid = false;
    }
    return valid;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", validateFields__19cFEStateCreateStep1);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::validateFields()
{
    bool ok = validateAccountName();
    // Each stage sets one result from a shared true value and the next stage tests a copy of it.
    bool yes = true;
    bool r = false;
    if (ok) {
        if (validatePassword()) {
            r = yes;
        }
    }
    bool t = r;
    r = false;
    if (t) {
        if (validateEmail()) {
            r = yes;
        }
    }
    return r;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", backupAccount__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::backupAccount()
{
    if (!Unknown6EC) {
        mOldPassword = mpAccount->Password;
        mOldConfirmPassword = mpAccount->ConfirmPassword;
        mOldMail = mpAccount->Mail;
        mOldInform = mpAccount->Inform;
        mOldShareInfo = mpAccount->ShareInfo;
    } else {
        mOldPassword.release();
        mOldConfirmPassword.release();
        mOldMail.release();
    }
    mpAccount->MailChanged = 0;
    mpAccount->PasswordChanged = 0;
    mpAccount->SpamChanged = 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", copyFieldsToAccount__19cFEStateCreateStep1);
#ifdef SKIP_ASM
// Copies the edited fields into the account.
void cFEStateCreateStep1::copyFieldsToAccount()
{
    mpAccount->Password = mOldPassword;
    mpAccount->ConfirmPassword = mOldConfirmPassword;
    mpAccount->Mail = mOldMail;
    mpAccount->Inform = mOldInform;
    mpAccount->ShareInfo = mOldShareInfo;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", submitChanges__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::submitChanges()
{
    checkAccountChanges();
    if (!mpAccount->MailChanged && !mpAccount->PasswordChanged && !mpAccount->SpamChanged) {
        gotoState(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(getEngine()));
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_NoButton);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP210EditingAccount");
        popup->info.mtMessage.eType = ePopupStringType_ID;
        popup->info.miMiscData = 0x81D;
        popup->info.setReceivePrevCommand(false);
        showPopup(popup);
        LobbyMan::mLobbyMan->editAccount(mpAccount);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", checkAccountChanges__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::checkAccountChanges()
{
    if (strcmp(mpAccount->Password, mOldPassword)) {
        mpAccount->PasswordChanged = 1;
    }
    if (strcmp(mpAccount->Mail, mOldMail)) {
        mpAccount->MailChanged = 1;
    }
    if (mpAccount->Inform != mOldInform || mpAccount->ShareInfo != mOldShareInfo) {
        mpAccount->SpamChanged = 1;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", __19cFEStateCreateStep2P9cUIEngine);
#ifdef SKIP_ASM
cFEStateCreateStep2::cFEStateCreateStep2(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    mHashName = 0x4E;
    CheckConnection = 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateScreen__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onCreateScreen()
{
    mpAccount = &LobbyMan::mLobbyMan->newaccount;
    mScreenBuilt = 0;
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("211create_step2"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    mpAccount->Legal = 0;
    Unknown6DC = 0;
    updateMonth();
    updateDay();
    updateYear();
    updateGender();
    updateLegalList();
    cFEStateNet::onCreateScreen();
    mScreenBuilt = 1;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onUpdate__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetCreate__19cFEStateCreateStep2P8cUIThing);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("LBLegalYesNo")) {
        fillYesNoList(static_cast<cUIListBox*>(widget), 0);
    } else if (widget->getHashName() == GetHashValue32("LBMonth")) {
        initMonthList(static_cast<cUIListBox*>(widget), 1);
    } else if (widget->getHashName() == GetHashValue32("LBDay")) {
        initDayList(static_cast<cUIListBox*>(widget), 1, 0x7C1, 1);
    } else if (widget->getHashName() == GetHashValue32("LBYear")) {
        initYearList(static_cast<cUIListBox*>(widget), 0x7C1);
    } else if (widget->getHashName() == GetHashValue32("LBGender")) {
        initGenderList(static_cast<cUIListBox*>(widget), 1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetEvent__19cFEStateCreateStep2P8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONCHANGE:
        if (mScreenBuilt) {
            if (widget->getHashName() == GetHashValue32("LBMonth")) {
                mpAccount->BirthMonth = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData());
                cUIListBox* days = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBDay")));
                if (days) {
                    initDayList(days, mpAccount->BirthMonth, mpAccount->BirthYear, mpAccount->BirthDay);
                }
            }
            if (widget->getHashName() == GetHashValue32("LBYear")) {
                mpAccount->BirthYear = static_cast<cUIListBox*>(widget)->mCurrentEntry + 0x76C;
                char text[16];
                sprintf(text, "%d", mpAccount->BirthYear);
                static_cast<cUIListBox*>(widget)->setEntryByAsciiString(0, text, 0);
                mpAccount->ParentMail.release();
                cUIListBox* days = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBDay")));
                if (days) {
                    initDayList(days, mpAccount->BirthMonth, mpAccount->BirthYear, mpAccount->BirthDay);
                }
            }
            if (widget->getHashName() == GetHashValue32("LBDay")) {
                mpAccount->BirthDay = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData());
            }
            if (widget->getHashName() == GetHashValue32("LBGender")) {
                mpAccount->Gender = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData());
            }
            if (widget->getHashName() == GetHashValue32("LBLegalYesNo")) {
                mpAccount->Legal = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData()) == 1;
            }
        }
        break;
    case cUIState::kONNEXT:
        if (widget->getHashName() == GetHashValue32("StaticSubmit") && validateFields()) {
            submitAccount(1);
        }
        break;
    case cUIState::kONPREV:
        gotoState(new ("cFEStateCreateStep1", 0, 0) cFEStateCreateStep1(mpEngine, reinterpret_cast<void*>(1)));
        break;
    case cUIState::kONMISC: {
        cFEStateOnlineAgreement* agreement = new ("cFEStateOnlineAgreement", 0x100, 0) cFEStateOnlineAgreement(mpEngine);
        agreement->miMiscData = 0x16;
        gotoState(agreement);
        break;
    }
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", setupHelp__19cFEStateCreateStep2P8cUIState);
#ifdef SKIP_ASM
void cFEStateCreateStep2::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(5);
    help->muiScreenName = GetHashValue32("kT_HELP211CreateNewAccount");
    help->setDescription(0, GetHashValue32("kT_HELP211UniqueName"));
    help->setDescription(1, GetHashValue32("kT_HELP211Password"));
    help->setDescription(2, GetHashValue32("kT_HELP211ValidEmail"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), cFEStateNetHelpPopup::eHelpObjectType_HArrows);
    help->setOption(2, GetHashValue32("kT_HELPCmnSelectHighlight"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
    help->setOption(4, GetHashValue32("kT_HELPCmnMembershipAgreement"), cFEStateNetHelpPopup::eHelpObjectType_Circle);
    help->muiBottomText = GetHashValue32("kT_HELP211Note");
}
#endif

INCLUDE_ASM("fe/festatenetcreate", submitAccount__19cFEStateCreateStep2i);
#ifdef SKIP_ASM
void cFEStateCreateStep2::submitAccount(int unknown)
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(ePopupType_NoButton);
    popup->info.mtMessage.Data = GetHashValue32("kT_POPUP211Submitting");
    popup->info.mtMessage.eType = ePopupStringType_ID;
    popup->info.setReceivePrevCommand(false);
    popup->info.miMiscData = 0x820;
    showPopup(popup);
    if (unknown) {
        LobbyMan::mLobbyMan->connect(0);
    } else {
        LobbyMan::mLobbyMan->createAccount(&LobbyMan::mLobbyMan->newaccount);
    }
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_00464960);

INCLUDE_RODATA("fe/festatenetcreate", D_00464978);

INCLUDE_RODATA("fe/festatenetcreate", D_00464998);

INCLUDE_RODATA("fe/festatenetcreate", D_004649B8);

INCLUDE_RODATA("fe/festatenetcreate", D_004649D8);

INCLUDE_RODATA("fe/festatenetcreate", D_004649F8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464A08);

INCLUDE_RODATA("fe/festatenetcreate", D_00464A18);

INCLUDE_RODATA("fe/festatenetcreate", D_00464A28);

INCLUDE_RODATA("fe/festatenetcreate", D_00464A38);

INCLUDE_ASM("fe/festatenetcreate", onPopupEvent__19cFEStateCreateStep2P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x81F:
        onSaveAccountPopupEvent(popup, event);
        break;
    case 0x821:
        onSubmitPopupEvent(popup, event);
        break;
    case 0x822:
        onAgePopupEvent(popup, event);
        break;
    case 0x80E:
        onVerifyPopupEvent(popup, event);
        break;
    case 0x82C:
        onAccountMemPopupEvent(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onNetEvent__19cFEStateCreateStep2iPv);
#ifdef SKIP_ASM
int cFEStateCreateStep2::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0xC9:
        LobbyMan::mLobbyMan->createAccount(&LobbyMan::mLobbyMan->newaccount);
        break;
    case 0xCB: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_2Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP211Congratulations2"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        popup->info.miMiscData = 0x81F;
        popup->info.setReceivePrevCommand(false);
        showPopup(popup);
        break;
    }
    case 0xD4:
        LobbyMan::mLobbyMan->resetAccount();
        gotoState(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    case 0x102:
        onSubmitError(data);
        break;
    default:
        return cFEStateNet::onNetEvent(event, data);
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onSubmitError__19cFEStateCreateStep2Pv);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onSubmitError(void* data)
{
    tPersonaReply* reply = static_cast<tPersonaReply*>(data);
    switch (reply->Unknown08) {
    case 0x6475706C: // 'dupl'
        gotoState(new ("cFEStateCreateDuplicate", 0, 0)
                          cFEStateCreateDuplicate(mpEngine, reinterpret_cast<tNetAccount*>(1)));
        break;
    case 0x746F6F79: // 'tooy'
        checkAge(reply->Unknown0C);
        break;
    case 0x706D616C: // 'pmal'
        if (mpAccount->ParentMail.length()) {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_1Option);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP211InvalidParentalEmail"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
            popup->info.miMiscData = 0x822;
            showPopup(popup);
        } else {
            checkAge(0x11);
        }
        break;
    default:
        cFEStateNet::onNetEvent(reply->Unknown00, data);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onVerifyPopupEvent__19cFEStateCreateStep2P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onVerifyPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x14: {
        cFEStateNet::onPopupEvent(popup, event);
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->disconnect();
        LobbyMan::mLobbyMan->disconnect();
        cFEStateNetAccountMem* account = new ("cFEStateNetAccountMem", 0, 0)
            cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
        account->miMiscData = 0x832;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_00464AD0);

INCLUDE_ASM("fe/festatenetcreate", onAccountMemPopupEvent__19cFEStateCreateStep2P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onAccountMemPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x10:
    case 0x14:
        Unknown6D8 = 0;
        cFEStateNet::onPopupEvent(popup, event);
        break;
    case 0x11:
        Unknown6D8 = 1;
        cFEStateNet::onPopupEvent(popup, event);
        break;
    case 0x16:
        cFEStateNet::onPopupEvent(popup, event);
        if (Unknown6D8) {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_2Option);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP204SaveAccount"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
            popup->info.miMiscData = 0x81F;
            popup->info.setReceivePrevCommand(false);
            showPopup(popup);
        } else {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_1Option);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP201Verify"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
            popup->info.miMiscData = 0x80E;
            showPopup(popup);
            LobbyMan::mLobbyMan->accountname = static_cast<const char*>(mpAccount->Name);
            LobbyMan::mLobbyMan->password = static_cast<const char*>(mpAccount->Password);
            LobbyMan::mLobbyMan->authenticate();
        }
        Unknown6D8 = 0;
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onAgePopupEvent__19cFEStateCreateStep2P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onAgePopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0x16) {
        cFEStateNet::onPopupEvent(popup, 0x16);
        checkAge(0x11);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onSubmitPopupEvent__19cFEStateCreateStep2P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onSubmitPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        mpAccount->ParentMail = static_cast<const char*>(static_cast<cScreenPopup*>(popup)->mszInputText);
        submitAccount(0);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onSaveAccountPopupEvent__19cFEStateCreateStep2P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onSaveAccountPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF: {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cFEStateNetAccountMem* account = new ("cFEStateNetAccountMem", 0, 0)
            cFEStateNetAccountMem(mpEngine, this, 1, mpAccount->Name, mpAccount->Password);
        account->miMiscData = 0x82C;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case 0x10:
    case 0x14: {
        cFEStateNet::onPopupEvent(popup, event);
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP201Verify"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
        popup->info.miMiscData = 0x80E;
        showPopup(popup);
        LobbyMan::mLobbyMan->accountname = static_cast<const char*>(mpAccount->Name);
        LobbyMan::mLobbyMan->password = static_cast<const char*>(mpAccount->Password);
        LobbyMan::mLobbyMan->authenticate();
        break;
    }
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateMonth__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::updateMonth()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBMonth")));
    if (list) {
        unsigned char index = 0;
        list->getEntryByData(reinterpret_cast<void*>(mpAccount->BirthMonth), &index);
        list->setCurrentEntryByIndex(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateDay__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::updateDay()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBDay")));
    if (list) {
        unsigned char index = 0;
        list->getEntryByData(reinterpret_cast<void*>(mpAccount->BirthDay), &index);
        list->setCurrentEntryByIndex(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateYear__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::updateYear()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBYear")));
    if (list) {
        char year[16];
        sprintf(year, "%d", mpAccount->BirthYear);
        list->setEntryByAsciiString(0, year, 0);
        list->setCurrentEntryByIndex(mpAccount->BirthYear - 0x6C);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateGender__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::updateGender()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBGender")));
    if (list) {
        unsigned char index = 0;
        list->getEntryByData(reinterpret_cast<void*>(mpAccount->Gender), &index);
        list->setCurrentEntryByIndex(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateLegalList__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::updateLegalList()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBLegalYesNo")));
    if (list) {
        unsigned char index = 0;
        list->getEntryByData(reinterpret_cast<void*>(static_cast<int>(mpAccount->Legal != 0)), &index);
        list->setCurrentEntryByIndex(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", initGenderList__19cFEStateCreateStep2P10cUIListBoxi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::initGenderList(cUIListBox* list, int gender)
{
    list->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
    list->setWrap(true);
    unsigned char index = 0;
    list->addEntryByStringID(GetHashValue32("kT_CMNMale"), 0);
    list->addEntryByStringID(GetHashValue32("kT_CMNFemale"), reinterpret_cast<void*>(1));
    list->getEntryByData(reinterpret_cast<void*>(static_cast<int>(gender == 0)), &index);
    list->setCurrentEntryByIndex(index);
    list->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", initMonthList__19cFEStateCreateStep2P10cUIListBoxi);
#ifdef SKIP_ASM
// Retail never reads month; January is always selected first.
void cFEStateCreateStep2::initMonthList(cUIListBox* list, int month)
{
    list->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
    list->setWrap(true);
    unsigned char index = 0;
    list->addEntryByStringID(GetHashValue32("kT_CMNJanuary"), reinterpret_cast<void*>(1));
    list->addEntryByStringID(GetHashValue32("kT_CMNFebruary"), reinterpret_cast<void*>(2));
    list->addEntryByStringID(GetHashValue32("kT_CMNMarch"), reinterpret_cast<void*>(3));
    list->addEntryByStringID(GetHashValue32("kT_CMNApril"), reinterpret_cast<void*>(4));
    list->addEntryByStringID(GetHashValue32("kT_CMNMay"), reinterpret_cast<void*>(5));
    list->addEntryByStringID(GetHashValue32("kT_CMNJune"), reinterpret_cast<void*>(6));
    list->addEntryByStringID(GetHashValue32("kT_CMNJuly"), reinterpret_cast<void*>(7));
    list->addEntryByStringID(GetHashValue32("kT_CMNAugust"), reinterpret_cast<void*>(8));
    list->addEntryByStringID(GetHashValue32("kT_CMNSeptember"), reinterpret_cast<void*>(9));
    list->addEntryByStringID(GetHashValue32("kT_CMNOctober"), reinterpret_cast<void*>(10));
    list->addEntryByStringID(GetHashValue32("kT_CMNNovember"), reinterpret_cast<void*>(11));
    list->addEntryByStringID(GetHashValue32("kT_CMNDecember"), reinterpret_cast<void*>(12));
    list->getEntryByData(reinterpret_cast<void*>(1), &index);
    list->setCurrentEntryByIndex(index);
    list->setCurrentEntryByIndex(1);
    list->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", initYearList__19cFEStateCreateStep2P10cUIListBoxi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::initYearList(cUIListBox* list, int year)
{
    list->deleteAllEntries();
    list->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
    list->setWrap(true);
    list->setCallbackListBox(0x67);
    char text[16];
    sprintf(text, "%d", year);
    list->setEntryByAsciiString(0, text, 0);
    list->setCurrentEntryByIndex(year - 0x6C);
    list->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", initDayList__19cFEStateCreateStep2P10cUIListBoxiii);
#ifdef SKIP_ASM
void cFEStateCreateStep2::initDayList(cUIListBox* list, int month, int year, int day)
{
    int days = getDaysInMonth(month, year);
    list->deleteAllEntries();
    list->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
    list->setWrap(true);
    char text[16];
    for (int i = 1; i < days + 1; i++) {
        sprintf(text, "%d", i);
        list->addEntryByAsciiString(text, reinterpret_cast<void*>(i));
    }
    if (days < day) {
        day = days;
        mpAccount->BirthDay = days;
    }
    unsigned char index = 0;
    list->getEntryByData(reinterpret_cast<void*>(day), &index);
    list->setCurrentEntryByIndex(index);
    list->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", isLeapYear__19cFEStateCreateStep2i);
#ifdef SKIP_ASM
// Leap year.
bool cFEStateCreateStep2::isLeapYear(int year)
{
    bool leap = false;
    if (year % 4 == 0) {
        leap = true;
        if (year % 100 == 0) {
            leap = year % 400 == 0;
        }
    }
    return leap;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", getDaysInMonth__19cFEStateCreateStep2ii);
#ifdef SKIP_ASM
// The number of days in the month.
int cFEStateCreateStep2::getDaysInMonth(int month, int year)
{
    if (month == 2) {
        if (isLeapYear(year)) {
            return 29;
        }
        return 28;
    }
    if (month >= 8) {
        month++;
    }
    if (month % 2 == 1) {
        return 31;
    }
    return 30;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", isEmailValid__19cFEStateCreateStep2PCc);
#ifdef SKIP_ASM
bool cFEStateCreateStep2::isEmailValid(const char* email)
{
    int hasAt = 0;
    int hasDot = 0;
    int length = strlen(email);
    for (int i = 0; i < length; i++) {
        if (email[i] == '@') {
            hasAt = 1;
        } else if (email[i] == '.') {
            hasDot = 1;
        }
    }
    return hasAt && hasDot;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", validateFields__19cFEStateCreateStep2);
#ifdef SKIP_ASM
bool cFEStateCreateStep2::validateFields()
{
    return checkLegalAccepted() != 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", checkAge__19cFEStateCreateStep2i);
#ifdef SKIP_ASM
// Under-age players are turned away; 13 to 17 year olds are asked for a parent's e-mail. Returns 1 for adults.
int cFEStateCreateStep2::checkAge(int age)
{
    cPopupInfo info;
    if (age < 13) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP211UnderAge"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        return 0;
    }
    if (age < 18) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_EntryBox);
        popup->info.miMaxChars = 0x32;
        popup->info.setPopupTitle(GetHashValue32("kT_POPUPParentEmail"));
        popup->info.setPopupEntryBoxTitle(GetHashValue32("kT_POPUPParentEmail"));
        popup->info.setPopupEntryBoxInitial(mpAccount->ParentMail);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP211Age13to17"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x821;
        showPopup(popup);
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", checkLegalAccepted__19cFEStateCreateStep2);
#ifdef SKIP_ASM
int cFEStateCreateStep2::checkLegalAccepted()
{
    cPopupInfo info;
    if (!mpAccount->Legal) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP211AcceptLegal"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", __23cFEStateCreateDuplicateP9cUIEngineP11tNetAccount);
#ifdef SKIP_ASM
cFEStateCreateDuplicate::cFEStateCreateDuplicate(cUIEngine* engine, tNetAccount* account)
    : cFEStateNet(engine, 0)
{
    mpAccount = account;
    mHashName = 0x4F;
    CheckConnection = 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateScreen__23cFEStateCreateDuplicate);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::onCreateScreen()
{
    Unknown6D8 = &LobbyMan::mLobbyMan->newaccount;
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("212create_duplicate"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    fillNameChoices();
    cFEStateNet::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onUpdate__23cFEStateCreateDuplicate);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetCreate__23cFEStateCreateDuplicateP8cUIThing);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("SelectNew")) {
        widget->mMiscData = 4;
    } else if (!mpAccount && widget->getHashName() == GetHashValue32("TextTitle")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_TITLEDuplicateUser"));
    } else if (!mpAccount && widget->getHashName() == GetHashValue32("StaticMenuName")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_212SuggestedUser"));
    } else {
        for (int i = 0; i < 4; i++) {
            char name[64];
            sprintf(name, "SelectName%d", i);
            if (widget->getHashName() == GetHashValue32(name)) {
                static_cast<cUIText*>(widget)->setAsciiString(name);
                widget->mMiscData = i;
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetEvent__23cFEStateCreateDuplicateP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONNEXT:
        if (widget->getMiscData() == 4) {
            // The keyboard setup is written in both branches: retail merges the two calls.
            if (mpAccount) {
                openKeyboard(0, GetHashValue32("kT_TITLEDuplicateAccount"), "", false, -1, 0x10);
                static_cast<cKeyboardPopup*>(KeyboardPopup)->mbDisableForFirst = true;
                static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
                static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            } else {
                openKeyboard(0, GetHashValue32("kT_TITLEDuplicateUser"), "", false, -1, 0xC);
                static_cast<cKeyboardPopup*>(KeyboardPopup)->mbDisableForFirst = true;
                static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
                static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            }
        } else if (mpAccount) {
            Unknown6D8->Name = Unknown6D8->NameOptions[widget->getMiscData()];
            showSubmitting();
        } else {
            submitPersona(Unknown6D8->NameOptions[widget->getMiscData()]);
        }
        break;
    case cUIState::kONPREV:
        if (mpAccount) {
            BuddyMan::func_unknownInstance()->disconnect();
            LobbyMan::mLobbyMan->disconnect();
            cFEStateNetAccountMem* popup =
                new ("cFEStateNetAccountMem", 0, 0) cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
            popup->miMiscData = 0x832;
            mpScreen->getEngine()->getStateStack()->pushPopup(popup);
        } else {
            gotoState(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        }
        break;
    case cUIState::kONKEYBOARDEND:
        if (mpAccount) {
            Unknown6D8->Name = static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString;
            showSubmitting();
        } else {
            submitPersona(static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString);
        }
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", setupHelp__23cFEStateCreateDuplicateP8cUIState);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(3);
    if (mpAccount) {
        help->muiScreenName = GetHashValue32("kT_HELP212DuplicateAccountName");
        help->setDescription(0, GetHashValue32("kT_HELP212DuplicateAccountNameMessage"));
    } else {
        help->muiScreenName = GetHashValue32("kT_HELP212DuplicatePersona");
        help->setDescription(0, GetHashValue32("kT_HELP212DuplicatePersonaMessage"));
    }
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnSelectHighlight"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(2, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", showSubmitting__23cFEStateCreateDuplicate);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::showSubmitting()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(ePopupType_NoButton);
    popup->info.mtMessage.Data = GetHashValue32("kT_POPUP211Submitting");
    popup->info.mtMessage.eType = ePopupStringType_ID;
    popup->info.miMiscData = 0x820;
    popup->info.setReceivePrevCommand(false);
    showPopup(popup);
    LobbyMan::mLobbyMan->createAccount(&LobbyMan::mLobbyMan->newaccount);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", submitPersona__23cFEStateCreateDuplicatePCc);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::submitPersona(const char* persona)
{
    if (static_cast<int>(strlen(persona)) < 3) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP220PersonaNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x814;
        showPopup(popup);
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_NoButton);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP220SubmittingPersona");
        popup->info.mtMessage.eType = ePopupStringType_ID;
        popup->info.miMiscData = 0x815;
        popup->info.setReceivePrevCommand(false);
        showPopup(popup);
        LobbyMan::mLobbyMan->createPersona(persona);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", fillNameChoices__23cFEStateCreateDuplicate);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::fillNameChoices()
{
    for (int i = 0; i < 4; i++) {
        char name[64];
        sprintf(name, "SelectName%d", i);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (text) {
            if (i < Unknown6D8->NumNameOptions) {
                text->setAsciiString(Unknown6D8->NameOptions[i]);
                text->setStatic(false);
            } else {
                text->setAsciiString("");
                text->setStatic(true);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onNetEvent__23cFEStateCreateDuplicateiPv);
#ifdef SKIP_ASM
int cFEStateCreateDuplicate::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0xCB: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_2Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP211Congratulations2"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        popup->info.miMiscData = 0x81F;
        popup->info.setReceivePrevCommand(false);
        showPopup(popup);
        break;
    }
    case 0xD4:
        LobbyMan::mLobbyMan->resetAccount();
    case 0xD6:
        gotoState(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    case 0x102:
        if (static_cast<tPersonaReply*>(data)->Unknown08 == 0x6475706C) { // 'dupl'
            if (mPopup && (mPopup->miMiscData == 0x820 || mPopup->miMiscData == 0x815)) {
                mpEngine->getStateStack()->pop(1);
            }
            fillNameChoices();
        } else {
            cFEStateNet::onNetEvent(0x102, data);
        }
        break;
    default:
        return cFEStateNet::onNetEvent(event, data);
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onPopupEvent__23cFEStateCreateDuplicateP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x81F:
        onSaveAccountPopupEvent(popup, event);
        break;
    case 0x80E:
        onVerifyPopupEvent(popup, event);
        break;
    case 0x82C:
        onAccountMemPopupEvent(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onVerifyPopupEvent__23cFEStateCreateDuplicateP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::onVerifyPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x14: {
        cFEStateNet::onPopupEvent(popup, event);
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->disconnect();
        LobbyMan::mLobbyMan->disconnect();
        cFEStateNetAccountMem* account = new ("cFEStateNetAccountMem", 0, 0)
            cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
        account->miMiscData = 0x832;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onSaveAccountPopupEvent__23cFEStateCreateDuplicateP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::onSaveAccountPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF: {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cFEStateNetAccountMem* account = new ("cFEStateNetAccountMem", 0, 0)
            cFEStateNetAccountMem(mpEngine, this, 1, Unknown6D8->Name, Unknown6D8->Password);
        account->miMiscData = 0x82C;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case 0x10:
    case 0x14: {
        cFEStateNet::onPopupEvent(popup, event);
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP201Verify"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
        popup->info.miMiscData = 0x80E;
        showPopup(popup);
        LobbyMan::mLobbyMan->accountname = static_cast<const char*>(Unknown6D8->Name);
        LobbyMan::mLobbyMan->password = static_cast<const char*>(Unknown6D8->Password);
        LobbyMan::mLobbyMan->authenticate();
        break;
    }
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_00464B10);

INCLUDE_RODATA("fe/festatenetcreate", D_00464B20);

INCLUDE_RODATA("fe/festatenetcreate", D_00464B30);

INCLUDE_RODATA("fe/festatenetcreate", D_00464B40);

INCLUDE_RODATA("fe/festatenetcreate", D_00464B50);

INCLUDE_RODATA("fe/festatenetcreate", D_00464B60);

INCLUDE_RODATA("fe/festatenetcreate", D_00464B70);

INCLUDE_RODATA("fe/festatenetcreate", D_00464B80);

INCLUDE_RODATA("fe/festatenetcreate", D_00464B90);

INCLUDE_RODATA("fe/festatenetcreate", D_00464BA0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464BB0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464BC0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464BD0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464BE0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464BF0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464C08);

INCLUDE_RODATA("fe/festatenetcreate", D_00464C20);

INCLUDE_RODATA("fe/festatenetcreate", D_00464C38);

INCLUDE_RODATA("fe/festatenetcreate", D_00464C50);

INCLUDE_RODATA("fe/festatenetcreate", D_00464C68);

INCLUDE_RODATA("fe/festatenetcreate", D_00464C78);

INCLUDE_RODATA("fe/festatenetcreate", D_00464C90);

INCLUDE_RODATA("fe/festatenetcreate", D_00464CA0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464CB8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464CC8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464CE8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464D08);

INCLUDE_RODATA("fe/festatenetcreate", D_00464D30);

INCLUDE_RODATA("fe/festatenetcreate", D_00464D50);

INCLUDE_ASM("fe/festatenetcreate", onAccountMemPopupEvent__23cFEStateCreateDuplicateP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::onAccountMemPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x10:
    case 0x14:
        Unknown6D4 = 0;
        cFEStateNet::onPopupEvent(popup, event);
        break;
    case 0x11:
        Unknown6D4 = 1;
        cFEStateNet::onPopupEvent(popup, event);
        break;
    case 0x16:
        cFEStateNet::onPopupEvent(popup, event);
        if (Unknown6D4) {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_2Option);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP204SaveAccount"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
            popup->info.miMiscData = 0x81F;
            popup->info.setDefaultOption(0);
            popup->info.setReceivePrevCommand(false);
            showPopup(popup);
        } else {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_1Option);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP201Verify"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
            popup->info.miMiscData = 0x80E;
            showPopup(popup);
            LobbyMan::mLobbyMan->accountname = static_cast<const char*>(Unknown6D8->Name);
            LobbyMan::mLobbyMan->password = static_cast<const char*>(Unknown6D8->Password);
            LobbyMan::mLobbyMan->authenticate();
        }
        Unknown6D4 = 0;
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", __17cFEStateLobbyMenuP9cUIEngine);
#ifdef SKIP_ASM
cFEStateLobbyMenu::cFEStateLobbyMenu(cUIEngine* engine)
    : cFEStateNet(engine, 0)
{
    mHashName = 0x3C;
    mFirstPlayer = 0;
    mpPlayersMenu = 0;
    mpRoomMenusMenu = 0;
    for (int i = 0; i < 10; i++) {
        mpPlayerTexts[i] = 0;
    }
    mpInRoomText = 0;
    for (int j = 0; j < 4; j++) {
        mChannelLists[j] = 0;
        mChannelPairs[j] = 0;
        mpChannelArrows[j] = 0;
        mpChannelLocks[j] = 0;
        mChannelSelection[j] = 0;
    }
    mpPlayerUpArrow = 0;
    mpPlayerDownArrow = 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateScreen__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("231lobby_menu"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        blinkNotifyHints();
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateSkip__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::updateSkip()
{
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::construct();
    }
    if (!BuddyMan::mBuddyMan->isConnected()) {
        BuddyMan::mBuddyMan->reconnect();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->disconnect();
    }
    BuddyMan::mBuddyMan->setPresence(1, 2, 0, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onGainTransition__17cFEStateLobbyMenub);
#ifdef SKIP_ASM
bool cFEStateLobbyMenu::onGainTransition(bool first)
{
    if (first) {
        updateSkip();
        Unknown760 = 0;
        fillRoomLists();
        showPlayerListArrows();
        getSelectedRoom(mChannelPairs[0]);
    } else if (Unknown760) {
        fillRoomLists();
        if (Unknown764 < 4) {
            cUIListBox* list = mChannelLists[Unknown764];
            if (Unknown768 >= list->mNumEntries) {
                Unknown768 = list->mNumEntries - 1;
            }
            list->setCurrentEntryByIndex(Unknown768);
        }
        mpRoomMenusMenu->setSelectedByIndex(Unknown764);
        getSelectedRoom(mChannelPairs[Unknown764]);
        showPlayerListArrows();
        showHighlight(mChannelPairs[Unknown764]);
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onUpdate__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetCreate__17cFEStateLobbyMenuP8cUIThing);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onWidgetCreate(cUIThing* widget)
{
    char name[16];
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("MenuRoomMenus")) {
        mpRoomMenusMenu = static_cast<cUIMenu*>(widget);
    } else if (hashName == GetHashValue32("MenuPlayers")) {
        mpPlayersMenu = static_cast<cUIMenu*>(widget);
        static_cast<cUIMenu*>(widget)->setInputMap(1);
        mpPlayersMenu->setFocus(true);
        mpPlayersMenu->setScrollableMenu(1);
        mpPlayersMenu->setWrap(false);
        mpPlayersMenu->setOrientation(cUIThing::kORIENTATION_VERTICAL);
    } else if (hashName == GetHashValue32("TextVoiceChannel")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_231VoiceChannel"));
    } else if (hashName == GetHashValue32("3inroom")) {
        mpInRoomText = static_cast<cUIText*>(widget);
    } else if (hashName == GetHashValue32("TextCreateRoom")) {
        mpCreateRoomText = static_cast<cUIText*>(widget);
        widget->setMiscData(4);
    } else if (hashName == GetHashValue32("PairBeginner")) {
        mChannelPairs[0] = widget;
        widget->setMiscData(0);
    } else if (hashName == GetHashValue32("PairVoice")) {
        mChannelPairs[1] = widget;
        widget->setMiscData(1);
    } else if (hashName == GetHashValue32("PairAdvanced")) {
        mChannelPairs[2] = widget;
        widget->setMiscData(2);
    } else if (hashName == GetHashValue32("PairExpert")) {
        mChannelPairs[3] = widget;
        widget->setMiscData(3);
    } else if (hashName == GetHashValue32("ArrowBeginner")) {
        mpChannelArrows[0] = widget;
        widget->setVisible(true);
    } else if (hashName == GetHashValue32("ArrowVoice")) {
        mpChannelArrows[1] = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("ArrowAdvanced")) {
        mpChannelArrows[2] = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("ArrowElite")) {
        mpChannelArrows[3] = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("player up")) {
        mpPlayerUpArrow = widget;
    } else if (hashName == GetHashValue32("player down")) {
        mpPlayerDownArrow = widget;
    } else if (hashName == GetHashValue32("ListBoxBeginnerChannel")) {
        mChannelLists[0] = static_cast<cUIListBox*>(widget);
        widget->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
    } else if (hashName == GetHashValue32("ListBoxVoiceChannel")) {
        mChannelLists[1] = static_cast<cUIListBox*>(widget);
        widget->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
    } else if (hashName == GetHashValue32("ListBoxAdvancedChannel")) {
        mChannelLists[2] = static_cast<cUIListBox*>(widget);
        widget->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
    } else if (hashName == GetHashValue32("ListBoxExpertChannel")) {
        mChannelLists[3] = static_cast<cUIListBox*>(widget);
        widget->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
    } else if (hashName == GetHashValue32("LockBeginner")) {
        mpChannelLocks[0] = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("LockVoice")) {
        mpChannelLocks[1] = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("LockAdvanced")) {
        mpChannelLocks[2] = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("LockElite")) {
        mpChannelLocks[3] = widget;
        widget->setVisible(false);
    } else {
        cUIText** slot = mpPlayerTexts;
        int i;
        for (i = 0;; slot++, i++) {
            if (i >= 10) {
                return;
            }
            sprintf(name, "TextPlayer%d", i);
            if (hashName == GetHashValue32(name)) {
                break;
            }
        }
        *slot = static_cast<cUIText*>(widget);
        widget->setMiscData(i);
    }
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_00464DA0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464DB0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464DC0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464DD0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464DE8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464E00);

INCLUDE_RODATA("fe/festatenetcreate", D_00464E10);

INCLUDE_RODATA("fe/festatenetcreate", D_00464E20);

INCLUDE_RODATA("fe/festatenetcreate", D_00464E30);

INCLUDE_RODATA("fe/festatenetcreate", D_00464E40);

INCLUDE_RODATA("fe/festatenetcreate", D_00464E50);

INCLUDE_RODATA("fe/festatenetcreate", D_00464E60);

INCLUDE_RODATA("fe/festatenetcreate", D_00464E70);

INCLUDE_RODATA("fe/festatenetcreate", D_00464E80);

INCLUDE_RODATA("fe/festatenetcreate", D_00464E90);

INCLUDE_RODATA("fe/festatenetcreate", D_00464EA0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464EB0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464EC8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464EE0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464EF8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464F10);

INCLUDE_RODATA("fe/festatenetcreate", D_00464F20);

INCLUDE_RODATA("fe/festatenetcreate", D_00464F30);

INCLUDE_RODATA("fe/festatenetcreate", D_00464F40);

INCLUDE_RODATA("fe/festatenetcreate", D_00464F50);

INCLUDE_RODATA("fe/festatenetcreate", D_00464F60);

INCLUDE_ASM("fe/festatenetcreate", onWidgetEvent__17cFEStateLobbyMenuP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONCHANGE:
        for (int i = 0; i < 4; i++) {
            if (widget == mChannelLists[i]) {
                mChannelSelection[i] = static_cast<cUIListBox*>(widget)->mCurrentEntry;
                mFirstPlayer = 0;
                Unknown774 = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData());
                bool locked = LobbyMan::mLobbyMan->isRoomLocked(Unknown774);
                mpChannelLocks[i]->setVisible(locked);
                LobbyMan::mLobbyMan->peekRoom(Unknown774);
                break;
            }
        }
        break;
    case cUIState::kONNEXT: {
        cUIListBox* list = 0;
        if (widget == mpCreateRoomText) {
            cFEStateNetCreateRoomPopup* popup =
                new ("cFEStateNetCreateRoomPopup", 0, 0) cFEStateNetCreateRoomPopup(mpEngine, this);
            popup->miMiscData = 0x823;
            mpScreen->getEngine()->getStateStack()->pushPopup(popup);
        }
        for (int i = 0; i < 4; i++) {
            if (widget == mChannelPairs[i]) {
                list = mChannelLists[i];
                break;
            }
        }
        if (list && reinterpret_cast<int>(list->getCurrentEntryData()) != -1) {
            joinRoom(reinterpret_cast<int>(list->getCurrentEntryData()), 0);
        }
        break;
    }
    case cUIState::kONPREV:
        gotoState(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        break;
    case cUIState::kONOPTION: {
        Unknown760 = 1;
        int item = mpRoomMenusMenu->getSelected()->getMiscData();
        Unknown764 = item;
        if (item < 4) {
            Unknown768 = mChannelLists[item]->mCurrentEntry;
        }
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
    case cUIState::kONMISC:
        if (mAttrState.mHasPopup == 0) {
            openMessenger();
        }
        break;
    case cUIState::kONKEYBOARDEND:
        onKeyboardDone();
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onKeyboardDone__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onKeyboardDone()
{
    if (KeyboardPopup->miMiscData == 8) {
        joinRoom(mJoinRoomName, static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", joinRoom__17cFEStateLobbyMenuiPCc);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::joinRoom(int room, const char* password)
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(ePopupType_NoButton);
    popup->info.mtMessage.Data = GetHashValue32("kT_POPUP231EnteringRoom");
    popup->info.mtMessage.eType = ePopupStringType_ID;
    popup->info.setReceivePrevCommand(false);
    popup->info.miMiscData = 0x829;
    showPopup(popup);
    if (!password || !strlen(password)) {
        mJoinedWithPassword = 0;
        LobbyMan::mLobbyMan->joinRoom(room, 0);
    } else {
        mJoinedWithPassword = 1;
        LobbyMan::mLobbyMan->joinRoom(room, password);
    }
    mJoinRoomName = LobbyMan::mLobbyMan->getRoomName(room);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", joinRoom__17cFEStateLobbyMenuPCcT1);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::joinRoom(const char* room, const char* password)
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(ePopupType_NoButton);
    popup->info.mtMessage.Data = GetHashValue32("kT_POPUP231EnteringRoom");
    popup->info.mtMessage.eType = ePopupStringType_ID;
    popup->info.miMiscData = 0x829;
    popup->info.setReceivePrevCommand(false);
    showPopup(popup);
    if (!password || !strlen(password)) {
        mJoinedWithPassword = 0;
        LobbyMan::mLobbyMan->joinRoom(room, 0);
    } else {
        mJoinedWithPassword = 1;
        LobbyMan::mLobbyMan->joinRoom(room, password);
    }
    mJoinRoomName = room;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", createRoom__17cFEStateLobbyMenuPCcN21);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::createRoom(const char* name, const char* unknown, const char* password)
{
    if (!strlen(name)) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP231UniqueRoom"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x824;
        showPopup(popup);
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_NoButton);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP231SubmittingCreateRoom");
        popup->info.mtMessage.eType = ePopupStringType_ID;
        popup->info.miMiscData = 0x828;
        popup->info.setReceivePrevCommand(false);
        showPopup(popup);
        LobbyMan* lobby = LobbyMan::mLobbyMan;
        lobby->createRoom(unknown, name, strlen(password) ? password : 0);
    }
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_00464FA8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464FC0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464FD8);

INCLUDE_ASM("fe/festatenetcreate", onNetEvent__17cFEStateLobbyMenuiPv);
#ifdef SKIP_ASM
int cFEStateLobbyMenu::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0xE0:
        updateRoomInfo(Unknown774);
        break;
    case 0xDF: {
        Unknown764 = mpRoomMenusMenu->getSelected()->mMiscData;
        if (Unknown764 < 4) {
            Unknown76C = mChannelLists[Unknown764]->getCurrentAsciiText();
        }
        fillRoomLists();
        clampRoomSelection();
        break;
    }
    case 0xDC:
    case 0xE4:
        gotoState(new ("cFEStateChatRoom", 0, 0) cFEStateChatRoom(mpEngine));
        break;
    case 0x102:
        onRoomReply(event, data);
        break;
    default:
        return cFEStateNet::onNetEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onRoomReply__17cFEStateLobbyMenuiPv);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onRoomReply(int event, void* data)
{
    if (mAttrState.mHasPopup) {
        switch (mPopup->miMiscData) {
        case 0x828:
            onCreateRoomError(data);
            break;
        case 0x829:
            onJoinRoomError(data);
            break;
        default:
            cFEStateNet::onNetEvent(event, data);
            break;
        }
    } else {
        cFEStateNet::onNetEvent(event, data);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onJoinRoomError__17cFEStateLobbyMenuPv);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onJoinRoomError(void* data)
{
    tPersonaReply* reply = static_cast<tPersonaReply*>(data);
    switch (reply->Unknown08) {
    case 0x66756C6C: // 'full'
    case 0x75726F6D: { // 'urom'
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP231InvalidRoom"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x82B;
        showPopup(popup);
        break;
    }
    case 0x70617373: // 'pass'
        if (!mJoinedWithPassword) {
            const char* room = mJoinRoomName;
            sprintf(mPasswordPrompt, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_POPUP231RoomPassword")),
                    room);
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_2Option);
            popup->info.setPopupMessage(mPasswordPrompt);
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_POPUP231EnterPassword"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_BTNCancel"));
            popup->info.miMiscData = 0x82A;
            showPopup(popup);
        } else {
            cFEStateNet::onNetEvent(reply->Unknown00, data);
        }
        break;
    default:
        cFEStateNet::onNetEvent(reply->Unknown00, data);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateRoomError__17cFEStateLobbyMenuPv);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onCreateRoomError(void* data)
{
    tPersonaReply* reply = static_cast<tPersonaReply*>(data);
    switch (reply->Unknown08) {
    case 0x66756C6C: { // 'full'
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP231MaxRooms"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x825;
        showPopup(popup);
        break;
    }
    case 0x6475706C: { // 'dupl'
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP231AlreadyExists"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x826;
        showPopup(popup);
        break;
    }
    case 0x66696C74: { // 'filt'
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNProfanityRoom"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x827;
        showPopup(popup);
        break;
    }
    default:
        cFEStateNet::onNetEvent(reply->Unknown00, data);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetMenu__17cFEStateLobbyMenuP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateLobbyMenu::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (menu == mpRoomMenusMenu) {
        if (event == cUIMenu::kSCROLLCHANGE) {
            showHighlight(menu->getSelected());
            getSelectedRoom(menu->getSelected());
        }
        return cUIThing::kDODEFAULT;
    }
    if (menu == mpPlayersMenu) {
        if (event == cUIMenu::kSCROLLUPDATE) {
            mFirstPlayer = item;
            updateRoomInfo(Unknown774);
        }
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetPair__17cFEStateLobbyMenuP7cUIPairUi);
#ifdef SKIP_ASM
// 86.36%: retail reads the entry count but omits the branch on an empty list
// and its delay slot. See docs/problematic_functions.md.
int cFEStateLobbyMenu::onWidgetPair(cUIPair* pair, unsigned int event)
{
    if (event == 1) {
        return cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND;
    }
    if (event == 0) {
        cUIListBox** list = mChannelLists;
        cUIThing** channel = mChannelPairs;
        int index = 0;
        do {
            ++index;
            if (pair == *channel) {
                if (!(*list)->getNumEntries()) {
                    break;
                }
                return cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND;
            }
            ++list;
            ++channel;
        } while (index < 4);
    }
    return cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateRoomPopupEvent__17cFEStateLobbyMenuP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onCreateRoomPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cFEStateNetCreateRoomPopup* room = static_cast<cFEStateNetCreateRoomPopup*>(popup);
        createRoom(room->mRoomName, room->mChannelName, room->mPassword);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onRoomPasswordPopupEvent__17cFEStateLobbyMenuP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onRoomPasswordPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        openKeyboard(0, GetHashValue32("kT_POPUP231EnterPassword"), "", 0, 8, 0x3F);
        static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onPopupEvent__17cFEStateLobbyMenuP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x823:
        onCreateRoomPopupEvent(popup, event);
        break;
    case 0x82A:
        onRoomPasswordPopupEvent(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", setupHelp__17cFEStateLobbyMenuP8cUIState);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(6);
    help->muiScreenName = GetHashValue32("kT_HELP231MainLobby");
    help->setDescription(0, GetHashValue32("kT_HELP231LobbyMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), cFEStateNetHelpPopup::eHelpObjectType_HArrows);
    help->setOption(2, GetHashValue32("kT_HELP231ScrollUserList"), cFEStateNetHelpPopup::eHelpObjectType_Analog);
    help->setOption(3, GetHashValue32("kT_HELP231EnterRoom"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(4, GetHashValue32("kT_BTNEAMessenger"), cFEStateNetHelpPopup::eHelpObjectType_Circle);
    help->setOption(5, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", showHighlight__17cFEStateLobbyMenuP8cUIThing);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::showHighlight(cUIThing* pair)
{
    hideHighlights();
    for (int i = 0; i < 4; i++) {
        if (pair == mChannelPairs[i]) {
            mpChannelArrows[i]->setVisible(true);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", hideHighlights__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::hideHighlights()
{
    for (int i = 0; i < 4; i++) {
        mpChannelArrows[i]->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", clampRoomSelection__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::clampRoomSelection()
{
    for (unsigned int i = 0; i < 4; i++) {
        if (!(mChannelSelection[i] < mChannelLists[i]->mNumEntries)) {
            mChannelSelection[i] = mChannelLists[i]->mNumEntries - 1;
        }
        if (mChannelLists[i]->mNumEntries) {
            mChannelLists[i]->setCurrentEntryByIndex(mChannelSelection[i]);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", fillRoomLists__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::fillRoomLists()
{
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    int numRooms = lobby->getRoomCount();
    cBXString name;
    cBXString channel;
    cBXString room;
    int count[4]; // not cleared in retail
    for (int i = 0; i < 4; i++) {
        mChannelLists[i]->deleteAllEntries();
    }
    for (int i = 0; i < numRooms; i++) {
        // The argument is the room's index; the declared parameter type is a guess.
        name = lobby->getRoomName(i);
        int dot = name.find('.', 0);
        channel = name.left(dot);
        int last = name.length() - 1;
        room = name.right(last - dot);
        cUIListBox* list;
        int type;
        if (strcmp(channel, kpLevelBeginner) == 0) {
            type = 0;
            list = mChannelLists[0];
            count[0]++;
        } else if (strcmp(channel, kpLevelIntermediate) == 0) {
            type = 1;
            list = mChannelLists[1];
            count[1]++;
        } else if (strcmp(channel, kpLevelAdvanced) == 0) {
            type = 2;
            list = mChannelLists[2];
            count[2]++;
        } else if (strcmp(channel, kpLevelElite) == 0) {
            type = 3;
            list = mChannelLists[3];
            count[3]++;
        } else {
            continue;
        }
        if (count[type] == 0) {
            bool locked = LobbyMan::mLobbyMan->isRoomLocked(i);
            mpChannelLocks[type]->setVisible(locked);
        }
        list->addEntryByAsciiString(room, reinterpret_cast<void*>(i));
        list->setStatic(false);
    }
    for (int i = 0; i < 4; i++) {
        if (count[i] == 0) {
            mChannelLists[i]->addEntryByStringID(GetHashValue32("kT_231NoAvailableRooms"), reinterpret_cast<void*>(-1));
            mChannelLists[i]->setStatic(true);
        }
    }
    clampRoomSelection();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", getSelectedRoom__17cFEStateLobbyMenuP8cUIThing);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::getSelectedRoom(cUIThing* pair)
{
    int room = -1;
    for (int i = 0; i < 4; i++) {
        if (pair == mChannelPairs[i]) {
            if (mChannelLists[i]->mNumEntries) {
                room = reinterpret_cast<int>(mChannelLists[i]->getCurrentEntryData());
                bool locked = LobbyMan::mLobbyMan->isRoomLocked(room);
                mpChannelLocks[i]->setVisible(locked);
            }
        } else {
            mpChannelLocks[i]->setVisible(false);
        }
    }
    if (room != -1) {
        Unknown774 = room;
        mFirstPlayer = 0;
        updateRoomInfo(room);
        LobbyMan::mLobbyMan->peekRoom(room);
    } else {
        unsigned short text[40];
        sprintf(text, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_231PlayersInRoom")), 0);
        mpInRoomText->setUnicodeString(text);
        updateRoomInfo(-1);
        LobbyMan::mLobbyMan->peekRoom(-1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateRoomInfo__17cFEStateLobbyMenui);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::updateRoomInfo(int room)
{
    showRoomPlayers(room);
    showPlayerListArrows();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", showRoomPlayers__17cFEStateLobbyMenui);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::showRoomPlayers(int room)
{
    if (room != -1) {
        LobbyMan* lobby = LobbyMan::mLobbyMan;
        mNumPlayers = lobby->getUserCount();
        unsigned short text[40];
        sprintf(text, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_231PlayersInRoom")), mNumPlayers);
        mpInRoomText->setUnicodeString(text);
        unsigned char count = mNumPlayers;
        mpPlayersMenu->mScrollItemNum = count;
        for (int i = 0; i < 10; i++) {
            int index = mFirstPlayer + i;
            if (index < mNumPlayers) {
                mpPlayerTexts[i]->setAsciiString(lobby->getUserName(index, 0));
                mpPlayerTexts[i]->setMiscData(index);
                mpPlayerTexts[i]->setVisible(true);
                mpPlayerTexts[i]->setStatic(false);
            } else {
                mpPlayerTexts[i]->setVisible(false);
                mpPlayerTexts[i]->setStatic(true);
            }
        }
    } else {
        mNumPlayers = 0;
        for (int i = 0; i < 10; i++) {
            mpPlayerTexts[i]->setVisible(false);
            mpPlayerTexts[i]->setStatic(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", showPlayerListArrows__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::showPlayerListArrows()
{
    if (mFirstPlayer == 0) {
        mpPlayerUpArrow->setVisible(false);
    } else {
        mpPlayerUpArrow->setVisible(true);
    }
    if (mFirstPlayer + 10 >= mNumPlayers) {
        mpPlayerDownArrow->setVisible(false);
    } else {
        mpPlayerDownArrow->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", __26cFEStateNetCreateRoomPopupP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateNetCreateRoomPopup::cFEStateNetCreateRoomPopup(cUIEngine* engine, cUIState* parentState)
    : cFEStateNet(engine, parentState)
{
    mHashName = 0x47;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateScreen__26cFEStateNetCreateRoomPopup);
#ifdef SKIP_ASM
void cFEStateNetCreateRoomPopup::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("232CreateRoomPopup"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onUpdate__26cFEStateNetCreateRoomPopup);
#ifdef SKIP_ASM
void cFEStateNetCreateRoomPopup::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetCreate__26cFEStateNetCreateRoomPopupP8cUIThing);
#ifdef SKIP_ASM
void cFEStateNetCreateRoomPopup::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("LBChannelName")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        list->addEntryByStringID(GetHashValue32("kT_POPUP232Beginner"), reinterpret_cast<void*>(2));
        list->addEntryByStringID(GetHashValue32("kT_POPUP232Advanced"), reinterpret_cast<void*>(1));
        list->addEntryByStringID(GetHashValue32("kT_POPUP232Elite"), 0);
        list->addEntryByStringID(GetHashValue32("kT_POPUP232Voice"), reinterpret_cast<void*>(3));
        mChannelName = kpLevelBeginner;
        mpChannelListBox = widget;
    } else if (hashName == GetHashValue32("EnterRoomName")) {
        static_cast<cUIText*>(widget)->setAsciiString("");
        mpRoomNameInput = widget;
    } else if (hashName == GetHashValue32("EnterPassword")) {
        static_cast<cUIText*>(widget)->setAsciiString("");
        mpPasswordInput = widget;
    } else if (hashName == GetHashValue32("PairChannelName")) {
        widget->mMiscData = 0;
    } else if (hashName == GetHashValue32("PairRoomName")) {
        widget->mMiscData = 1;
    } else if (hashName == GetHashValue32("PairPassword")) {
        widget->mMiscData = 2;
    } else if (hashName == GetHashValue32("TextDone")) {
        widget->mMiscData = 3;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetPair__26cFEStateNetCreateRoomPopupP7cUIPairUi);
#ifdef SKIP_ASM
int cFEStateNetCreateRoomPopup::onWidgetPair(cUIPair* pair, unsigned int event)
{
    return cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetEvent__26cFEStateNetCreateRoomPopupP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateNetCreateRoomPopup::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONNEXT:
        switch (widget->getMiscData()) {
        case 1:
            openKeyboard(static_cast<cUIText*>(mpRoomNameInput), GetHashValue32("kT_POPUP231NewRoom"), mRoomName, false, 1, 8);
            static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            break;
        case 2:
            openKeyboard(static_cast<cUIText*>(mpPasswordInput), GetHashValue32("kT_POPUP231AddPassword"), mPassword, false, 2, 8);
            static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            break;
        case 3:
            if (validateRoomName()) {
                mpParentState->onPopupEvent(this, 0xF);
            }
            break;
        }
        break;
    case cUIState::kONPREV:
        mpParentState->onPopupEvent(this, 0x14);
        break;
    case cUIState::kONCHANGE:
        if (widget == mpChannelListBox) {
            switch (reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData())) {
            case 0:
                mChannelName = kpLevelElite;
                break;
            case 1:
                mChannelName = kpLevelAdvanced;
                break;
            case 2:
                mChannelName = kpLevelBeginner;
                break;
            case 3:
                mChannelName = kpLevelIntermediate;
                break;
            }
        }
        break;
    case cUIState::kONKEYBOARDEND:
        switch (KeyboardPopup->miMiscData) {
        case 1:
            mRoomName = static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString;
            static_cast<cUIText*>(mpRoomNameInput)->setAsciiString(mRoomName);
            break;
        case 2:
            mPassword = static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString;
            static_cast<cUIText*>(mpPasswordInput)->setAsciiString(mPassword);
            break;
        }
        // fall through
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", validateRoomName__26cFEStateNetCreateRoomPopup);
#ifdef SKIP_ASM
bool cFEStateNetCreateRoomPopup::validateRoomName()
{
    if (!strlen(mRoomName)) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP231UniqueRoom"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.setLayerOffset(3);
        popup->info.miMiscData = 0x847;
        showPopup(popup);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onNetEvent__26cFEStateNetCreateRoomPopupiPv);
#ifdef SKIP_ASM
int cFEStateNetCreateRoomPopup::onNetEvent(int event, void* data)
{
    return mpParentState->handleEvent(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", setupHelp__26cFEStateNetCreateRoomPopupP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetCreateRoomPopup::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP232CreateRoom");
    help->setDescription(0, GetHashValue32("kT_HELP232CreateRoomMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), cFEStateNetHelpPopup::eHelpObjectType_HArrows);
    help->setOption(2, GetHashValue32("kT_HELPCmnSelectHighlight"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", __13cFEStateLoginP9cUIEngine);
#ifdef SKIP_ASM
cFEStateLogin::cFEStateLogin(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    mHashName = 0x33;
    Unknown6D0 = 0;
    CheckConnection = 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", _$_13cFEStateLogin);
#ifdef SKIP_ASM
cFEStateLogin::~cFEStateLogin()
{
    if (Unknown6D0) {
        delete[] Unknown6D0;
        Unknown6D0 = 0;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateScreen__13cFEStateLogin);
#ifdef SKIP_ASM
void cFEStateLogin::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("201login_type"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cFEStateNet::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onUpdate__13cFEStateLogin);
#ifdef SKIP_ASM
void cFEStateLogin::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetCreate__13cFEStateLoginP8cUIThing);
#ifdef SKIP_ASM
void cFEStateLogin::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("TextUseAccount")) {
        widget->setMiscData(0);
        unsigned short text[64];
        const unsigned short* label = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_CMNUse"));
        usprintf(text, D_004A1BF8, label, AccountData.strAccountName);
        static_cast<cUIText*>(widget)->setUnicodeString(text);
        widget->setVisible(true);
        if (!strlen(AccountData.strAccountName)) {
            static_cast<cUIText*>(widget)->setUseStaticColour(true);
            widget->setStatic(true);
            widget->setVisible(false);
        }
    } else if (widget->getHashName() == GetHashValue32("1rectangle")) {
        if (!strlen(AccountData.strAccountName)) {
            widget->setVisible(false);
        } else {
            widget->setVisible(true);
        }
    } else if (widget->getHashName() == GetHashValue32("4rectangle")) {
        if (!strlen(AccountData.strAccountName)) {
            widget->setVisible(false);
        } else {
            widget->setVisible(true);
        }
    } else if (widget->getHashName() == GetHashValue32("TextCreateAccount")) {
        widget->setMiscData(2);
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextExistingAccount")) {
        widget->setMiscData(1);
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("TextDelectAccount")) {
        widget->setMiscData(3);
        unsigned short text[64];
        const unsigned short* label = SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_BTNDelete"));
        usprintf(text, D_004A1BF8, label, AccountData.strAccountName);
        static_cast<cUIText*>(widget)->setUnicodeString(text);
        widget->setVisible(true);
        if (!strlen(AccountData.strAccountName)) {
            static_cast<cUIText*>(widget)->setUseStaticColour(true);
            widget->setStatic(true);
            widget->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onNetEvent__13cFEStateLoginiPv);
#ifdef SKIP_ASM
int cFEStateLogin::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0xC8: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP201Verify"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
        popup->info.miMiscData = 0x80E;
        showPopup(popup);
        break;
    }
    case 0xC9:
        LobbyMan::mLobbyMan->accountname = AccountData.strAccountName;
        LobbyMan::mLobbyMan->password = AccountData.strAccountPassword;
        LobbyMan::mLobbyMan->authenticate();
        break;
    case 0xD4:
        gotoState(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    default:
        return cFEStateNet::onNetEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onNetConfigPopupEvent__13cFEStateLoginP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateLogin::onNetConfigPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->disconnect();
        LobbyMan::mLobbyMan->disconnect();
        cFEStateNet::onPopupEvent(popup, event);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onAccountMemPopupEvent__13cFEStateLoginP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateLogin::onAccountMemPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cUIThing* widget = mpScreen->getObjectByHashName(GetHashValue32("TextUseAccount"));
        if (widget) {
            onWidgetCreate(widget);
        }
        widget = mpScreen->getObjectByHashName(GetHashValue32("TextDelectAccount"));
        if (widget) {
            onWidgetCreate(widget);
        }
        widget = mpScreen->getObjectByHashName(GetHashValue32("1rectangle"));
        if (widget) {
            onWidgetCreate(widget);
        }
        widget = mpScreen->getObjectByHashName(GetHashValue32("4rectangle"));
        if (widget) {
            onWidgetCreate(widget);
        }
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu0000")));
        if (menu && menu->getSelected() && menu->getSelected()->isStatic()) {
            menu->setSelectedByIndex(1);
        }
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onNetworkSettingsPopupEvent__13cFEStateLoginP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateLogin::onNetworkSettingsPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
        Unknown6B0 = 1;
        if (gotoState(new ("cFEStateNetConfig", 0, 0) cFEStateNetConfig(mpEngine))) {
            if (!BuddyMan::mBuddyMan) {
                BuddyMan::construct();
            }
            if (!BuddyMan::mBuddyMan->isConnected()) {
                BuddyMan::mBuddyMan->reconnect();
            }
            if (!BuddyMan::mBuddyMan) {
                LobbyMan::mLobbyMan->disconnect();
            }
            BuddyMan::mBuddyMan->disconnect();
            LobbyMan::mLobbyMan->disconnect();
            getConnMan()->disconnect(0);
        }
        break;
    case 0x10:
    case 0x14:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onPopupEvent__13cFEStateLoginP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateLogin::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x80E:
        onNetConfigPopupEvent(popup, event);
        break;
    case 0x82C:
        onAccountMemPopupEvent(popup, event);
        break;
    case 0x848:
        onNetworkSettingsPopupEvent(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetEvent__13cFEStateLoginP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateLogin::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT:
        switch (widget->getMiscData()) {
        case 0:
            LobbyMan::mLobbyMan->accountname = static_cast<const char*>(SSXApp->UserName);
            LobbyMan::mLobbyMan->password = static_cast<const char*>(SSXApp->Password);
            LobbyMan::mLobbyMan->connect(0);
            break;
        case 2:
            gotoState(new ("cFEStateCreateStep1", 0, 0) cFEStateCreateStep1(mpEngine, reinterpret_cast<void*>(1)));
            break;
        case 1:
            gotoState(new ("cFEUseExistingAccount", 0, 0) cFEUseExistingAccount(mpEngine));
            break;
        case 3: {
            cFEStateNetAccountMem* popup =
                new ("cFEStateNetAccountMem", 0, 0) cFEStateNetAccountMem(mpEngine, this, 3, 0, 0);
            popup->miMiscData = 0x82C;
            mpScreen->getEngine()->getStateStack()->pushPopup(popup);
            break;
        }
        }
        break;
    case cUIState::kONPREV: {
        if (Unknown6D0) {
            delete[] Unknown6D0;
            Unknown6D0 = 0;
        }
        const unsigned short* disconnecting =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_POPUPCMNDisconnecting"));
        const char* disconnectID = "kT_POPUPCMNDisconnect";
        const unsigned short* disconnect = SSXApp->getFELocale()->getStringByHash(GetHashValue32(disconnectID));
        const char* format = "%s\\\\\\\\%s";
        int length = USTR_length(disconnecting) + USTR_length(disconnect) + strlen(format) + 1;
        Unknown6D0 = reinterpret_cast<char*>(new ("cFEStateLogin", 0x100, 0) unsigned short[length]);
        cScreenPopup* popup = createPopup();
        cPopupInfo& info = popup->info;
        if (Unknown6D0) {
            sprintf(reinterpret_cast<unsigned short*>(Unknown6D0), format, disconnecting, disconnect);
            info.setPopupMessage(reinterpret_cast<unsigned short*>(Unknown6D0));
        } else {
            info.setPopupMessage(GetHashValue32(disconnectID));
        }
        info.setPopupType(ePopupType_2Option);
        info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        info.setDefaultOption(1);
        info.miMiscData = 0x848;
        showPopup(popup);
        break;
    }
    case cUIState::kONMISC: {
        cFEStateOnlineAgreement* agreement = new ("cFEStateOnlineAgreement", 0x100, 0) cFEStateOnlineAgreement(mpEngine);
        agreement->miMiscData = 0x12;
        gotoState(agreement);
        break;
    }
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", setupHelp__13cFEStateLoginP8cUIState);
#ifdef SKIP_ASM
void cFEStateLogin::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP201SelectLoginType");
    help->setDescription(0, GetHashValue32("kT_HELP201SelectLoginTypeMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnSelectHighlight"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(2, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
    help->setOption(3, GetHashValue32("kT_HELPCmnMembershipAgreement"), cFEStateNetHelpPopup::eHelpObjectType_Circle);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", __22cFEStateOnlineMainMenuP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOnlineMainMenu::cFEStateOnlineMainMenu(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    mHashName = 0x3B;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateScreen__22cFEStateOnlineMainMenu);
#ifdef SKIP_ASM
void cFEStateOnlineMainMenu::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("230online_main_menu"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    if (!LobbyMan::mLobbyMan->state) {
        showConnectionLost();
    }
    if (cGameComm::mGameComm) {
        cGameComm::destroy();
    }
    cAudioInterface::bxAudio()->SetFrontEndMusicState(1);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onUpdate__22cFEStateOnlineMainMenu);
#ifdef SKIP_ASM
void cFEStateOnlineMainMenu::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetCreate__22cFEStateOnlineMainMenuP8cUIThing);
#ifdef SKIP_ASM
void cFEStateOnlineMainMenu::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("TextQuickMatchup")) {
        widget->setMiscData(1);
    } else if (widget->getHashName() == GetHashValue32("TextLobby")) {
        widget->setMiscData(2);
    } else if (widget->getHashName() == GetHashValue32("TextStats")) {
        widget->setMiscData(3);
    } else if (widget->getHashName() == GetHashValue32("TextSetupCharacter")) {
        widget->setMiscData(0);
    } else if (widget->getHashName() == GetHashValue32("TextOnlineAgreement")) {
        widget->setMiscData(4);
    } else if (widget->getHashName() == GetHashValue32("TextLogoff")) {
        widget->setMiscData(5);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", setupHelp__22cFEStateOnlineMainMenuP8cUIState);
#ifdef SKIP_ASM
void cFEStateOnlineMainMenu::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP230OnlineMainMenu");
    help->setDescription(0, GetHashValue32("kT_HELP230OnlineMainMenuMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnSelectHighlight"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(2, GetHashValue32("kT_BTNEAMessenger"), cFEStateNetHelpPopup::eHelpObjectType_Circle);
    help->setOption(3, GetHashValue32("kT_HELP230ReturnToMainMenu"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_004650A0);

INCLUDE_RODATA("fe/festatenetcreate", D_004650B8);

INCLUDE_RODATA("fe/festatenetcreate", D_004650D0);

INCLUDE_RODATA("fe/festatenetcreate", D_004650F0);

INCLUDE_RODATA("fe/festatenetcreate", D_00465108);

INCLUDE_RODATA("fe/festatenetcreate", D_00465128);

INCLUDE_RODATA("fe/festatenetcreate", D_00465148);

INCLUDE_RODATA("fe/festatenetcreate", D_00465160);

INCLUDE_RODATA("fe/festatenetcreate", D_00465178);

INCLUDE_RODATA("fe/festatenetcreate", D_00465198);

INCLUDE_RODATA("fe/festatenetcreate", D_004651B0);

INCLUDE_RODATA("fe/festatenetcreate", D_004651C8);

INCLUDE_RODATA("fe/festatenetcreate", D_004651E0);

INCLUDE_RODATA("fe/festatenetcreate", D_004651F8);

INCLUDE_RODATA("fe/festatenetcreate", D_00465208);

INCLUDE_RODATA("fe/festatenetcreate", D_00465218);

INCLUDE_RODATA("fe/festatenetcreate", D_00465228);

INCLUDE_RODATA("fe/festatenetcreate", D_00465238);

INCLUDE_RODATA("fe/festatenetcreate", D_00465248);

INCLUDE_RODATA("fe/festatenetcreate", D_00465260);

INCLUDE_RODATA("fe/festatenetcreate", D_00465278);

INCLUDE_RODATA("fe/festatenetcreate", D_00465290);

INCLUDE_RODATA("fe/festatenetcreate", D_004652B0);

INCLUDE_RODATA("fe/festatenetcreate", D_004652C0);

INCLUDE_RODATA("fe/festatenetcreate", D_004652D0);

INCLUDE_RODATA("fe/festatenetcreate", D_004652E0);

INCLUDE_RODATA("fe/festatenetcreate", D_004652F0);

INCLUDE_RODATA("fe/festatenetcreate", D_00465300);

INCLUDE_RODATA("fe/festatenetcreate", D_00465318);

INCLUDE_RODATA("fe/festatenetcreate", D_00465330);

INCLUDE_RODATA("fe/festatenetcreate", D_00465348);

INCLUDE_RODATA("fe/festatenetcreate", D_00465360);

INCLUDE_RODATA("fe/festatenetcreate", D_00465380);

INCLUDE_RODATA("fe/festatenetcreate", D_00465398);

INCLUDE_RODATA("fe/festatenetcreate", D_004653A8);

INCLUDE_RODATA("fe/festatenetcreate", D_004653C8);

INCLUDE_RODATA("fe/festatenetcreate", D_004653F0);

INCLUDE_RODATA("fe/festatenetcreate", D_00465408);

INCLUDE_RODATA("fe/festatenetcreate", D_00465420);

INCLUDE_RODATA("fe/festatenetcreate", D_00465430);

INCLUDE_RODATA("fe/festatenetcreate", D_00465440);

INCLUDE_RODATA("fe/festatenetcreate", D_00465458);

INCLUDE_RODATA("fe/festatenetcreate", D_00465470);

INCLUDE_RODATA("fe/festatenetcreate", D_00465480);

INCLUDE_RODATA("fe/festatenetcreate", D_004654A0);

INCLUDE_RODATA("fe/festatenetcreate", D_004654C0);
