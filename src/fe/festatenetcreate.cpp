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
struct tUnknownPersonaReply {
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

INCLUDE_ASM("fe/festatenetcreate", func_001B7E40__21cFEStateNetAccountMemi);
#ifdef SKIP_ASM
// 94%: same calls; register allocation and where retail loads sprintf's destination differ. See
// docs/problematic_functions.md.
void cFEStateNetAccountMem::func_001B7E40(int result)
{
    unsigned int option0 = GetHashValue32("kT_BTNOK");
    unsigned int option1 = 0;
    unsigned short* message = 0;
    bool showCardRemoved = true;
    unsigned short slot[0x10];
    usprintf(slot, "%d", 1);
    switch (result) {
    case 2: {
        unsigned short* text;
        if (UnknownB04 == 0) {
            if (func_00265CB0(SharedLoginMan)) {
                sprintf(Unknown702,
                        SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVNotFormattedPS2")), slot);
                text = Unknown702;
            } else {
                func_001B8238();
                text = Unknown702;
            }
        } else {
            func_001B83C0();
            text = Unknown702;
        }
        message = text;
        showCardRemoved = false;
        option0 = GetHashValue32("kT_MEMOVRetry");
        option1 = GetHashValue32("kT_CMNContinue");
        break;
    }
    case 3:
        sprintf(Unknown702, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOnlineTooBigPS2")), slot,
                0x11);
        message = Unknown702;
        showCardRemoved = false;
        option0 = GetHashValue32("kT_MEMOVRetry");
        option1 = GetHashValue32("kT_CMNContinue");
        break;
    case 5:
        if (Unknown6DC == 3) {
            const unsigned short* login =
                SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_POPUPCMNEABigLogin"));
            const unsigned short* format =
                SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOnlineCorruptPS2"));
            sprintf(Unknown702, format, login, slot);
            message = Unknown702;
            showCardRemoved = false;
        } else {
            func_001B83C0();
            message = Unknown702;
        }
        option0 = GetHashValue32("kT_MEMOVRetry");
        option1 = GetHashValue32("kT_CMNContinue");
        break;
    case 1:
    case 4:
    case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24:
        func_001B83C0();
        message = Unknown702;
        option0 = GetHashValue32("kT_MEMOVRetry");
        option1 = GetHashValue32("kT_CMNContinue");
        break;
    case 0: {
        bool failed = SharedLoginMan->State == 0x16;
        if (failed) {
            if (func_00265D68(SharedLoginMan)) {
                sprintf(Unknown702,
                        SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVNotDetectedPS2")), slot);
                message = Unknown702;
            } else {
                sprintf(Unknown702, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFEFormatFailed")),
                        slot);
                message = Unknown702;
            }
            option0 = GetHashValue32("kT_MEMOVRetry");
            option1 = GetHashValue32("kT_CMNContinue");
        }
        break;
    }
    }
    if (showCardRemoved && Unknown6D8) {
        sprintf(Unknown702, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_POPUPCMNCardRemoved")), slot);
        message = Unknown702;
        option0 = GetHashValue32("kT_MEMOVRetry");
        option1 = GetHashValue32("kT_CMNContinue");
    }
    int defaultOption = -1;
    if (option1 == 0) {
        defaultOption = 0;
    }
    if (Unknown6DC == 0x17) {
        option1 = 0;
        option0 = GetHashValue32("kT_CMNContinue");
    }
    func_001B7650(defaultOption, 0, option0, option1, 0, message);
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_00464588);

INCLUDE_ASM("fe/festatenetcreate", func_001B8238__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
// The format goes in a local so the destination's address is taken after the lookup, as in retail.
void cFEStateNetAccountMem::func_001B8238()
{
    unsigned short slot[0x10];
    usprintf(slot, "%d", 1);
    switch (Unknown6DC) {
    case 3:
    case 0x17: {
        const unsigned short* login =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_POPUPCMNEABigLogin"));
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFENotDetectedFile"));
        sprintf(Unknown702, format, 1, login);
        break;
    }
    case 9:
    case 0xF:
    case 0x11: {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFENotDetectedSize"));
        sprintf(Unknown702, format, 1, 0x11);
        break;
    }
    case 0x1C: {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVNotDetectedPS2"));
        sprintf(Unknown702, format, slot);
        break;
    }
    }
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_00464608);

INCLUDE_RODATA("fe/festatenetcreate", D_00464628);

INCLUDE_RODATA("fe/festatenetcreate", D_00464640);

INCLUDE_ASM("fe/festatenetcreate", func_001B83C0__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::func_001B83C0()
{
    unsigned short slot[0x10];
    usprintf(slot, "%d", 1);
    switch (Unknown6DC) {
    case 3: {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVLoadFailedPS2NGC"));
        sprintf(Unknown702, format, slot);
        break;
    }
    case 9:
    case 0x11:
    case 0x1C: {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVSaveFailed"));
        sprintf(Unknown702, format, slot);
        break;
    }
    case 0x17: {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVDeleteFailedError"));
        sprintf(Unknown702, format, slot);
        break;
    }
    case 0xF: {
        const unsigned short* format =
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFEFormatFailed"));
        sprintf(Unknown702, format, slot);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onPopupEvent__21cFEStateNetAccountMemP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetAccountMem::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (Unknown6DC) {
    case 7:
    case 0xD:
    case 0x15:
    case 0x19:
        switch (event) {
        case 0xF:
            cFEStateNet::onPopupEvent(popup, 0xF);
            if (func_00265D68(SharedLoginMan)) {
                Unknown6D4 = 2;
                func_001B70D0(func_001B8890(Unknown6DC));
            } else if (Unknown6D8) {
                Unknown6D4 = 6;
                func_001B70D0(func_001B8890(Unknown6DC));
            } else if (popup->getMiscData()) {
                func_001B70D0(popup->getMiscData());
            }
            break;
        case 0x10:
        case 0x14:
            cFEStateNet::onPopupEvent(popup, event);
            if (Unknown6DC == 0x19 || Unknown6DC == 0xD || Unknown6DC == 7) {
                Unknown6D0 = 0x11;
            } else {
                Unknown6D0 = 0x10;
            }
            break;
        case 0x16:
            cFEStateNet::onPopupEvent(popup, 0x16);
            mpParentState->onPopupEvent(this, Unknown6D0);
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
                Unknown6D0 = 0;
                Unknown6D4 = 0;
                Unknown6D8 = 0;
                func_001B70D0(UnknownB0C);
            } else {
                Unknown6D0 = 0x10;
            }
            break;
        case 0x10:
        case 0x14:
            cFEStateNet::onPopupEvent(popup, event);
            Unknown6D0 = 0xF;
            break;
        case 0x16:
            cFEStateNet::onPopupEvent(popup, 0x16);
            if (Unknown6D0) {
                mpParentState->onPopupEvent(this, Unknown6D0);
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
            Unknown6D0 = 0x11;
            break;
        case 0x10:
        case 0x14:
            cFEStateNet::onPopupEvent(popup, event);
            Unknown6D0 = 0xF;
            break;
        case 0x16:
            cFEStateNet::onPopupEvent(popup, 0x16);
            if (Unknown6D0) {
                mpParentState->onPopupEvent(this, Unknown6D0);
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
                Unknown6D0 = 0x10;
            } else {
                Unknown6D0 = 0;
                Unknown6D4 = 0;
                Unknown6D8 = 0;
                UnknownB08 = 0;
                UnknownB0C = 0;
                func_001B70D0(0);
            }
            break;
        case 0x16:
            cFEStateNet::onPopupEvent(popup, 0x16);
            if (Unknown6D0) {
                mpParentState->onPopupEvent(this, Unknown6D0);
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

INCLUDE_ASM("fe/festatenetcreate", func_001B8890__21cFEStateNetAccountMemi);
#ifdef SKIP_ASM
int cFEStateNetAccountMem::func_001B8890(int code)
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
    : cFEStateNet(engine, 0), Unknown6F0(0)
{
    if (unknown) {
        setHashName(0x4D);
    } else {
        setHashName(0x50);
    }
    Unknown6EC = unknown;
    Unknown6A8 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateScreen__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::onCreateScreen()
{
    if (Unknown6EC) {
        mpAccount = &LobbyMan::mLobbyMan->Unknown260;
    } else {
        mpAccount = &LobbyMan::mLobbyMan->Unknown2B0;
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
        func_001B95C0();
        func_001B9610();
        func_001B9678();
        func_001B96E0();
        func_001B97B0();
        func_001B9740();
        func_001BA178();
        if (Unknown6F0) {
            Unknown6F0->setStatic(!func_001B9558());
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
        func_001A9A18(static_cast<cUIListBox*>(widget), 1);
    } else if (widget->getHashName() == GetHashValue32("StaticContinue")) {
        if (Unknown6EC) {
            static_cast<cUIText*>(widget)->setUseStaticColour(true);
            widget->setStatic(true);
        } else {
            static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_CMNSubmit"));
        }
        Unknown6F0 = widget;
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
            mpAccount->Unknown38 = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData()) == 1;
        }
        if (widget->getHashName() == GetHashValue32("LBShareInfoYesNo") && widget) {
            mpAccount->Unknown3C = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData()) == 1;
        }
        break;
    case cUIState::kONNEXT:
        if (widget->getHashName() == GetHashValue32("StaticAccountName")) {
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterAccountName")));
            if (text) {
                func_001A9150(text, GetHashValue32("kT_210AccountName"), mpAccount->Unknown00, false, 10, 0x10);
                static_cast<cKeyboardPopup*>(Unknown69C)->mbDisableForFirst = true;
                static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
                static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            }
        } else if (widget->getHashName() == GetHashValue32("StaticPassword")) {
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterPassword")));
            if (text) {
                func_001A9150(text, GetHashValue32("kT_210Password"), mpAccount->Unknown04, true, 11, 0x10);
                static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            }
        } else if (widget->getHashName() == GetHashValue32("StaticConfirmPassword")) {
            cUIText* text
                = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterConfirmPassword")));
            if (text) {
                func_001A9150(text, GetHashValue32("kT_210ConfirmPassword"), mpAccount->Unknown08, true, 12, 0x10);
                static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            }
        } else if (widget->getHashName() == GetHashValue32("StaticEmail")) {
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterEmail")));
            if (text) {
                func_001A9150(text, GetHashValue32("kT_210EmailAddress"), mpAccount->Unknown0C, false, 13, 0x32);
                static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            }
        } else if (widget->getHashName() == GetHashValue32("StaticContinue")) {
            if (func_001BA110()) {
                if (Unknown6EC) {
                    func_001A8A40(new ("cFEStateCreateStep2", 0, 0) cFEStateCreateStep2(mpEngine));
                } else {
                    func_001BA280();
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
            func_001BA218();
            func_001A8A40(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        }
        break;
    case cUIState::kONKEYBOARDEND:
        func_001B9820();
        if (Unknown6F0) {
            Unknown6F0->setStatic(!func_001B9558());
        }
        break;
    case cUIState::kONMISC: {
        cFEStateOnlineAgreement* agreement = new ("cFEStateOnlineAgreement", 0x100, 0) cFEStateOnlineAgreement(mpEngine);
        if (Unknown6EC) {
            agreement->miMiscData = 0x14;
        } else {
            agreement->miMiscData = 0x15;
        }
        func_001A8A40(agreement);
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

INCLUDE_ASM("fe/festatenetcreate", func_001DE868__19cFEStateCreateStep1P8cUIState);
#ifdef SKIP_ASM
void cFEStateCreateStep1::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(5);
    help->muiScreenName = GetHashValue32("kT_HELP211CreateNewAccount");
    help->setDescription(0, GetHashValue32("kT_HELP211UniqueName"));
    help->setDescription(1, GetHashValue32("kT_HELP211Password"));
    help->setDescription(2, GetHashValue32("kT_HELP211ValidEmail"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), 4);
    help->setOption(2, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    help->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), 1);
    help->setOption(4, GetHashValue32("kT_HELPCmnMembershipAgreement"), 2);
    help->muiBottomText = GetHashValue32("kT_HELP211Note");
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B91C8__19cFEStateCreateStep1P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep1::func_001B91C8(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF: {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cFEStateNetAccountMem* account = new ("cFEStateNetAccountMem", 0, 0)
            cFEStateNetAccountMem(mpEngine, this, 1, mpAccount->Unknown00, mpAccount->Unknown04);
        account->miMiscData = 0x82C;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case 0x10:
    case 0x14:
        func_001A8A40(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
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

INCLUDE_ASM("fe/festatenetcreate", func_001B92C8__19cFEStateCreateStep1P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep1::func_001B92C8(cUIState* popup, unsigned int event)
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
            popup->info.setPopupType(2);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP204SaveAccount"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
            popup->info.miMiscData = 0x81E;
            popup->info.setDefaultOption(0);
            popup->info.setReceivePrevCommand(false);
            func_001A9BC0(popup);
        } else {
            func_001A8A40(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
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
        func_001B91C8(popup, event);
        break;
    case 0x82C:
        func_001B92C8(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001A8E40__19cFEStateCreateStep1iPv);
#ifdef SKIP_ASM
// Event 0xCE asks whether to save the account.
int cFEStateCreateStep1::func_001A8E40(int event, void* data)
{
    if (event == 0xCE) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(2);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP204SaveAccount"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        popup->info.miMiscData = 0x81E;
        popup->info.setDefaultOption(0);
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
        return -1;
    }
    return cFEStateNet::func_001A8E40(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B9558__19cFEStateCreateStep1);
#ifdef SKIP_ASM
// 93.85%: only stage 2's branch comes out as beqzl. See docs/problematic_functions.md.
bool cFEStateCreateStep1::func_001B9558()
{
    // Each stage sets its result from one shared true value (retail loads the 1 once, for every movn).
    tUnknownNetAccount* a = mpAccount;
    bool yes = true;
    bool ok = false;
    if (a->Unknown00.length()) {
        if (a->Unknown04.length()) {
            ok = yes;
        }
    }
    bool ok2 = ok;
    if (ok2) {
        ok2 = false;
        if (a->Unknown08.length()) {
            ok2 = yes;
        }
    }
    bool ok3 = false;
    if (ok2) {
        if (a->Unknown0C.length()) {
            ok3 = yes;
        }
    }
    return ok3;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B95C0__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::func_001B95C0()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterAccountName")));
    if (text) {
        text->setAsciiString(mpAccount->Unknown00);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B9610__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::func_001B9610()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterPassword")));
    if (text) {
        func_001A98B8(mpAccount->Unknown04);
        text->setAsciiString(Unknown05C);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B9678__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::func_001B9678()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterConfirmPassword")));
    if (text) {
        func_001A98B8(mpAccount->Unknown08);
        text->setAsciiString(Unknown05C);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B96E0__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::func_001B96E0()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterEmail")));
    if (text && mpAccount->Unknown0C.length()) {
        func_001B9950(text, mpAccount->Unknown0C);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B9740__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::func_001B9740()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBInformYesNo")));
    if (list) {
        unsigned char index = 0;
        list->getEntryByData(reinterpret_cast<void*>(static_cast<int>(mpAccount->Unknown38 != 0)), &index);
        list->setCurrentEntryByIndex(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B97B0__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::func_001B97B0()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBShareInfoYesNo")));
    if (list) {
        unsigned char index = 0;
        list->getEntryByData(reinterpret_cast<void*>(static_cast<int>(mpAccount->Unknown3C != 0)), &index);
        list->setCurrentEntryByIndex(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B9820__19cFEStateCreateStep1);
#ifdef SKIP_ASM
// Takes the keyboard popup's text for the field it was opened for.
void cFEStateCreateStep1::func_001B9820()
{
    switch (Unknown69C->miMiscData) {
    case 0xB: // password
        if (Unknown6A4) {
            func_001A98B8(static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
            Unknown6A4->setAsciiString(Unknown05C);
        }
        mpAccount->Unknown04 = static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString;
        break;
    case 0xC: // password, again
        if (Unknown6A4) {
            func_001A98B8(static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
            Unknown6A4->setAsciiString(Unknown05C);
        }
        mpAccount->Unknown08 = static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString;
        break;
    case 0xA: // account name
        if (Unknown6A4) {
            Unknown6A4->setAsciiString(static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
        }
        mpAccount->Unknown00 = static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString;
        break;
    case 0xD: // e-mail
        mpAccount->Unknown0C = static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString;
        if (mpAccount->Unknown0C.length()) {
            func_001B9950(Unknown6A4, mpAccount->Unknown0C);
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B9950__19cFEStateCreateStep1P7cUITextPCc);
#ifdef SKIP_ASM
// The retail "%s %S" (unnamed; addressed without $gp).
extern char D_004A1BF8[];
// Defined in _Unknown/usprintf.cpp.
void usprintf(unsigned short* dest, const char* format, ...);

// The retail "..." (unnamed; addressed without $gp, so it is not a literal here).
extern const char D_004A1BD0[];

// Shows the string in the text widget, cut short with "..." if it doesn't fit.
void cFEStateCreateStep1::func_001B9950(cUIText* text, const char* string)
{
    bool truncated = false;
    t3Vector scale;
    text->getScale(scale);
    t3Vector size;
    text->getSize(size);
    cFont* font = text->getFont();
    font->setScale(scale.x, scale.y);
    int index = strlen(string) - 1;
    char buffer[80];
    strcpy(buffer, string);
    tRect rect;
    tRect dotsRect;
    const char* ellipsis = D_004A1BD0;
    text->getFont()->textExtent(ellipsis, &dotsRect, false);
    text->getFont()->textExtent(buffer, &rect, false);
    while (size.x - dotsRect.W < rect.W) {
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

INCLUDE_ASM("fe/festatenetcreate", func_001B9B18__19cFEStateCreateStep1);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::func_001B9B18()
{
    cPopupInfo info;
    bool valid = true;
    int length = strlen(mpAccount->Unknown0C);
    if (length == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210EmailMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        valid = false;
    }
    if (length < 7) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210EmailLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        valid = false;
    } else if (!func_001B9CD8(mpAccount->Unknown0C)) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210EmailInvalid"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        valid = false;
    }
    return valid;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B9CD8__19cFEStateCreateStep1PCc);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::func_001B9CD8(const char* email)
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

INCLUDE_ASM("fe/festatenetcreate", func_001B9D68__19cFEStateCreateStep1);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::func_001B9D68()
{
    cPopupInfo info;
    bool valid = true;
    int length = strlen(mpAccount->Unknown00);
    if (length == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210AccountNameMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        valid = false;
    } else if (length < 4 || length > 16) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210AccountNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        valid = false;
    } else if (mpAccount->Unknown00[0] >= '1' && mpAccount->Unknown00[0] <= '8') {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210AccountNameInvalid"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        valid = false;
    } else {
        for (int i = 0; i < length; i++) {
            char c = mpAccount->Unknown00[i];
            if (c != ' ' && !func_001B9F68(c, '0', '9') && !func_001B9F68(c, 'a', 'z') && !func_001B9F68(c, 'A', 'Z')) {
                cScreenPopup* popup = createPopup();
                popup->info.setPopupType(1);
                popup->info.setPopupMessage(GetHashValue32("kT_POPUP210AccountNameInvalid"));
                popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
                popup->info.miMiscData = 0x80D;
                func_001A9BC0(popup);
                valid = false;
                break;
            }
        }
    }
    return valid;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B9F68__19cFEStateCreateStep1ScScSc);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::func_001B9F68(signed char value, signed char min, signed char max)
{
    if (value <= max && value >= min) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001B9FA0__19cFEStateCreateStep1);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::func_001B9FA0()
{
    cPopupInfo info;
    bool valid = true;
    int length = strlen(mpAccount->Unknown04);
    if (length == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210PasswordMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        valid = false;
    } else if (length < 4 || length > 16) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210PasswordLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        valid = false;
    } else if (strcmp(mpAccount->Unknown04, mpAccount->Unknown08) != 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210PasswordMatch"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        valid = false;
    }
    return valid;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BA110__19cFEStateCreateStep1);
#ifdef SKIP_ASM
bool cFEStateCreateStep1::func_001BA110()
{
    bool ok = func_001B9D68();
    // Each stage sets one result from a shared true value and the next stage tests a copy of it.
    bool yes = true;
    bool r = false;
    if (ok) {
        if (func_001B9FA0()) {
            r = yes;
        }
    }
    bool t = r;
    r = false;
    if (t) {
        if (func_001B9B18()) {
            r = yes;
        }
    }
    return r;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BA178__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::func_001BA178()
{
    if (!Unknown6EC) {
        Unknown6D4 = mpAccount->Unknown04;
        Unknown6D8 = mpAccount->Unknown08;
        Unknown6DC = mpAccount->Unknown0C;
        Unknown6E0 = mpAccount->Unknown38;
        Unknown6E4 = mpAccount->Unknown3C;
    } else {
        Unknown6D4.release();
        Unknown6D8.release();
        Unknown6DC.release();
    }
    mpAccount->Unknown4C = 0;
    mpAccount->Unknown44 = 0;
    mpAccount->Unknown48 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BA218__19cFEStateCreateStep1);
#ifdef SKIP_ASM
// Copies the edited fields into the account.
void cFEStateCreateStep1::func_001BA218()
{
    mpAccount->Unknown04 = Unknown6D4;
    mpAccount->Unknown08 = Unknown6D8;
    mpAccount->Unknown0C = Unknown6DC;
    mpAccount->Unknown38 = Unknown6E0;
    mpAccount->Unknown3C = Unknown6E4;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BA280__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::func_001BA280()
{
    func_001BA358();
    if (!mpAccount->Unknown4C && !mpAccount->Unknown44 && !mpAccount->Unknown48) {
        func_001A8A40(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(getEngine()));
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(0);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP210EditingAccount");
        popup->info.mtMessage.eType = 3;
        popup->info.miMiscData = 0x81D;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
        LobbyMan::mLobbyMan->func_0025BF18(mpAccount);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BA358__19cFEStateCreateStep1);
#ifdef SKIP_ASM
void cFEStateCreateStep1::func_001BA358()
{
    if (strcmp(mpAccount->Unknown04, Unknown6D4)) {
        mpAccount->Unknown44 = 1;
    }
    if (strcmp(mpAccount->Unknown0C, Unknown6DC)) {
        mpAccount->Unknown4C = 1;
    }
    if (mpAccount->Unknown38 != Unknown6E0 || mpAccount->Unknown3C != Unknown6E4) {
        mpAccount->Unknown48 = 1;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", __19cFEStateCreateStep2P9cUIEngine);
#ifdef SKIP_ASM
cFEStateCreateStep2::cFEStateCreateStep2(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    mHashName = 0x4E;
    Unknown6A8 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateScreen__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onCreateScreen()
{
    mpAccount = &LobbyMan::mLobbyMan->Unknown260;
    Unknown6D4 = 0;
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("211create_step2"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    mpAccount->Unknown40 = 0;
    Unknown6DC = 0;
    func_001BB2D0();
    func_001BB340();
    func_001BB3B0();
    func_001BB440();
    func_001BB4B0();
    cFEStateNet::onCreateScreen();
    Unknown6D4 = 1;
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
        func_001A9A18(static_cast<cUIListBox*>(widget), 0);
    } else if (widget->getHashName() == GetHashValue32("LBMonth")) {
        func_001BB5D0(static_cast<cUIListBox*>(widget), 1);
    } else if (widget->getHashName() == GetHashValue32("LBDay")) {
        func_001BB840(static_cast<cUIListBox*>(widget), 1, 0x7C1, 1);
    } else if (widget->getHashName() == GetHashValue32("LBYear")) {
        func_001BB798(static_cast<cUIListBox*>(widget), 0x7C1);
    } else if (widget->getHashName() == GetHashValue32("LBGender")) {
        func_001BB520(static_cast<cUIListBox*>(widget), 1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetEvent__19cFEStateCreateStep2P8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONCHANGE:
        if (Unknown6D4) {
            if (widget->getHashName() == GetHashValue32("LBMonth")) {
                mpAccount->Unknown28 = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData());
                cUIListBox* days = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBDay")));
                if (days) {
                    func_001BB840(days, mpAccount->Unknown28, mpAccount->Unknown30, mpAccount->Unknown2C);
                }
            }
            if (widget->getHashName() == GetHashValue32("LBYear")) {
                mpAccount->Unknown30 = static_cast<cUIListBox*>(widget)->mCurrentEntry + 0x76C;
                char text[16];
                sprintf(text, "%d", mpAccount->Unknown30);
                static_cast<cUIListBox*>(widget)->setEntryByAsciiString(0, text, 0);
                mpAccount->Unknown10.release();
                cUIListBox* days = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBDay")));
                if (days) {
                    func_001BB840(days, mpAccount->Unknown28, mpAccount->Unknown30, mpAccount->Unknown2C);
                }
            }
            if (widget->getHashName() == GetHashValue32("LBDay")) {
                mpAccount->Unknown2C = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData());
            }
            if (widget->getHashName() == GetHashValue32("LBGender")) {
                mpAccount->Unknown34 = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData());
            }
            if (widget->getHashName() == GetHashValue32("LBLegalYesNo")) {
                mpAccount->Unknown40 = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData()) == 1;
            }
        }
        break;
    case cUIState::kONNEXT:
        if (widget->getHashName() == GetHashValue32("StaticSubmit") && func_001BBAA8()) {
            func_001BA9F8(1);
        }
        break;
    case cUIState::kONPREV:
        func_001A8A40(new ("cFEStateCreateStep1", 0, 0) cFEStateCreateStep1(mpEngine, reinterpret_cast<void*>(1)));
        break;
    case cUIState::kONMISC: {
        cFEStateOnlineAgreement* agreement = new ("cFEStateOnlineAgreement", 0x100, 0) cFEStateOnlineAgreement(mpEngine);
        agreement->miMiscData = 0x16;
        func_001A8A40(agreement);
        break;
    }
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001DE868__19cFEStateCreateStep2P8cUIState);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(5);
    help->muiScreenName = GetHashValue32("kT_HELP211CreateNewAccount");
    help->setDescription(0, GetHashValue32("kT_HELP211UniqueName"));
    help->setDescription(1, GetHashValue32("kT_HELP211Password"));
    help->setDescription(2, GetHashValue32("kT_HELP211ValidEmail"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), 4);
    help->setOption(2, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    help->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), 1);
    help->setOption(4, GetHashValue32("kT_HELPCmnMembershipAgreement"), 2);
    help->muiBottomText = GetHashValue32("kT_HELP211Note");
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BA9F8__19cFEStateCreateStep2i);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BA9F8(int unknown)
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(0);
    popup->info.mtMessage.Data = GetHashValue32("kT_POPUP211Submitting");
    popup->info.mtMessage.eType = 3;
    popup->info.setReceivePrevCommand(false);
    popup->info.miMiscData = 0x820;
    func_001A9BC0(popup);
    if (unknown) {
        LobbyMan::mLobbyMan->func_0025B6D8(0);
    } else {
        LobbyMan::mLobbyMan->func_0025B9C8(&LobbyMan::mLobbyMan->Unknown260);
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
        func_001BB158(popup, event);
        break;
    case 0x821:
        func_001BB0E8(popup, event);
        break;
    case 0x822:
        func_001BB098(popup, event);
        break;
    case 0x80E:
        func_001BADE8(popup, event);
        break;
    case 0x82C:
        func_001BAED8(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001A8E40__19cFEStateCreateStep2iPv);
#ifdef SKIP_ASM
int cFEStateCreateStep2::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xC9:
        LobbyMan::mLobbyMan->func_0025B9C8(&LobbyMan::mLobbyMan->Unknown260);
        break;
    case 0xCB: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(2);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP211Congratulations2"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        popup->info.miMiscData = 0x81F;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
        break;
    }
    case 0xD4:
        LobbyMan::mLobbyMan->func_00260F10();
        func_001A8A40(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    case 0x102:
        func_001BAC90(data);
        break;
    default:
        return cFEStateNet::func_001A8E40(event, data);
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BAC90__19cFEStateCreateStep2Pv);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BAC90(void* data)
{
    tUnknownPersonaReply* reply = static_cast<tUnknownPersonaReply*>(data);
    switch (reply->Unknown08) {
    case 0x6475706C: // 'dupl'
        func_001A8A40(new ("cFEStateCreateDuplicate", 0, 0)
                          cFEStateCreateDuplicate(mpEngine, reinterpret_cast<tUnknownNetAccount*>(1)));
        break;
    case 0x746F6F79: // 'tooy'
        func_001BBAC8(reply->Unknown0C);
        break;
    case 0x706D616C: // 'pmal'
        if (mpAccount->Unknown10.length()) {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(1);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP211InvalidParentalEmail"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
            popup->info.miMiscData = 0x822;
            func_001A9BC0(popup);
        } else {
            func_001BBAC8(0x11);
        }
        break;
    default:
        cFEStateNet::func_001A8E40(reply->Unknown00, data);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BADE8__19cFEStateCreateStep2P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BADE8(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x14: {
        cFEStateNet::onPopupEvent(popup, event);
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::func_00260F80();
        }
        if (!BuddyMan::mBuddyMan->func_00261460()) {
            BuddyMan::mBuddyMan->func_002613C8();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->func_0025B800();
        }
        BuddyMan::mBuddyMan->func_00261408();
        LobbyMan::mLobbyMan->func_0025B800();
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

INCLUDE_ASM("fe/festatenetcreate", func_001BAED8__19cFEStateCreateStep2P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BAED8(cUIState* popup, unsigned int event)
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
            popup->info.setPopupType(2);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP204SaveAccount"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
            popup->info.miMiscData = 0x81F;
            popup->info.setReceivePrevCommand(false);
            func_001A9BC0(popup);
        } else {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(1);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP201Verify"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
            popup->info.miMiscData = 0x80E;
            func_001A9BC0(popup);
            LobbyMan::mLobbyMan->Unknown48 = static_cast<const char*>(mpAccount->Unknown00);
            LobbyMan::mLobbyMan->Unknown4C = static_cast<const char*>(mpAccount->Unknown04);
            LobbyMan::mLobbyMan->func_0025C610();
        }
        Unknown6D8 = 0;
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BB098__19cFEStateCreateStep2P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BB098(cUIState* popup, unsigned int event)
{
    if (event == 0x16) {
        cFEStateNet::onPopupEvent(popup, 0x16);
        func_001BBAC8(0x11);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BB0E8__19cFEStateCreateStep2P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BB0E8(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        mpAccount->Unknown10 = static_cast<const char*>(static_cast<cScreenPopup*>(popup)->mszInputText);
        func_001BA9F8(0);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BB158__19cFEStateCreateStep2P8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BB158(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF: {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cFEStateNetAccountMem* account = new ("cFEStateNetAccountMem", 0, 0)
            cFEStateNetAccountMem(mpEngine, this, 1, mpAccount->Unknown00, mpAccount->Unknown04);
        account->miMiscData = 0x82C;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case 0x10:
    case 0x14: {
        cFEStateNet::onPopupEvent(popup, event);
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP201Verify"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
        popup->info.miMiscData = 0x80E;
        func_001A9BC0(popup);
        LobbyMan::mLobbyMan->Unknown48 = static_cast<const char*>(mpAccount->Unknown00);
        LobbyMan::mLobbyMan->Unknown4C = static_cast<const char*>(mpAccount->Unknown04);
        LobbyMan::mLobbyMan->func_0025C610();
        break;
    }
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BB2D0__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BB2D0()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBMonth")));
    if (list) {
        unsigned char index = 0;
        list->getEntryByData(reinterpret_cast<void*>(mpAccount->Unknown28), &index);
        list->setCurrentEntryByIndex(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BB340__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BB340()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBDay")));
    if (list) {
        unsigned char index = 0;
        list->getEntryByData(reinterpret_cast<void*>(mpAccount->Unknown2C), &index);
        list->setCurrentEntryByIndex(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BB3B0__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BB3B0()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBYear")));
    if (list) {
        char year[16];
        sprintf(year, "%d", mpAccount->Unknown30);
        list->setEntryByAsciiString(0, year, 0);
        list->setCurrentEntryByIndex(mpAccount->Unknown30 - 0x6C);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BB440__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BB440()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBGender")));
    if (list) {
        unsigned char index = 0;
        list->getEntryByData(reinterpret_cast<void*>(mpAccount->Unknown34), &index);
        list->setCurrentEntryByIndex(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BB4B0__19cFEStateCreateStep2);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BB4B0()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("LBLegalYesNo")));
    if (list) {
        unsigned char index = 0;
        list->getEntryByData(reinterpret_cast<void*>(static_cast<int>(mpAccount->Unknown40 != 0)), &index);
        list->setCurrentEntryByIndex(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BB520__19cFEStateCreateStep2P10cUIListBoxi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BB520(cUIListBox* list, int gender)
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

INCLUDE_ASM("fe/festatenetcreate", func_001BB5D0__19cFEStateCreateStep2P10cUIListBoxi);
#ifdef SKIP_ASM
// Retail never reads month; January is always selected first.
void cFEStateCreateStep2::func_001BB5D0(cUIListBox* list, int month)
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

INCLUDE_ASM("fe/festatenetcreate", func_001BB798__19cFEStateCreateStep2P10cUIListBoxi);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BB798(cUIListBox* list, int year)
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

INCLUDE_ASM("fe/festatenetcreate", func_001BB840__19cFEStateCreateStep2P10cUIListBoxiii);
#ifdef SKIP_ASM
void cFEStateCreateStep2::func_001BB840(cUIListBox* list, int month, int year, int day)
{
    int days = func_001BB9B0(month, year);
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
        mpAccount->Unknown2C = days;
    }
    unsigned char index = 0;
    list->getEntryByData(reinterpret_cast<void*>(day), &index);
    list->setCurrentEntryByIndex(index);
    list->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BB968__19cFEStateCreateStep2i);
#ifdef SKIP_ASM
// Leap year.
bool cFEStateCreateStep2::func_001BB968(int year)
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

INCLUDE_ASM("fe/festatenetcreate", func_001BB9B0__19cFEStateCreateStep2ii);
#ifdef SKIP_ASM
// The number of days in the month.
int cFEStateCreateStep2::func_001BB9B0(int month, int year)
{
    if (month == 2) {
        if (func_001BB968(year)) {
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

INCLUDE_ASM("fe/festatenetcreate", func_001BBA18__19cFEStateCreateStep2PCc);
#ifdef SKIP_ASM
bool cFEStateCreateStep2::func_001BBA18(const char* email)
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

INCLUDE_ASM("fe/festatenetcreate", func_001BBAA8__19cFEStateCreateStep2);
#ifdef SKIP_ASM
bool cFEStateCreateStep2::func_001BBAA8()
{
    return func_001BBC40() != 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BBAC8__19cFEStateCreateStep2i);
#ifdef SKIP_ASM
// Under-age players are turned away; 13 to 17 year olds are asked for a parent's e-mail. Returns 1 for adults.
int cFEStateCreateStep2::func_001BBAC8(int age)
{
    cPopupInfo info;
    if (age < 13) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP211UnderAge"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        return 0;
    }
    if (age < 18) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(-1);
        popup->info.miMaxChars = 0x32;
        popup->info.setPopupTitle(GetHashValue32("kT_POPUPParentEmail"));
        popup->info.setPopupEntryBoxTitle(GetHashValue32("kT_POPUPParentEmail"));
        popup->info.setPopupEntryBoxInitial(mpAccount->Unknown10);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP211Age13to17"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x821;
        func_001A9BC0(popup);
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BBC40__19cFEStateCreateStep2);
#ifdef SKIP_ASM
int cFEStateCreateStep2::func_001BBC40()
{
    cPopupInfo info;
    if (!mpAccount->Unknown40) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP211AcceptLegal"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", __23cFEStateCreateDuplicateP9cUIEngineP18tUnknownNetAccount);
#ifdef SKIP_ASM
cFEStateCreateDuplicate::cFEStateCreateDuplicate(cUIEngine* engine, tUnknownNetAccount* account)
    : cFEStateNet(engine, 0)
{
    mpAccount = account;
    mHashName = 0x4F;
    Unknown6A8 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateScreen__23cFEStateCreateDuplicate);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::onCreateScreen()
{
    Unknown6D8 = &LobbyMan::mLobbyMan->Unknown260;
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("212create_duplicate"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    func_001BC400();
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
                func_001A9150(0, GetHashValue32("kT_TITLEDuplicateAccount"), "", false, -1, 0x10);
                static_cast<cKeyboardPopup*>(Unknown69C)->mbDisableForFirst = true;
                static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
                static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            } else {
                func_001A9150(0, GetHashValue32("kT_TITLEDuplicateUser"), "", false, -1, 0xC);
                static_cast<cKeyboardPopup*>(Unknown69C)->mbDisableForFirst = true;
                static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
                static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            }
        } else if (mpAccount) {
            Unknown6D8->Unknown00 = Unknown6D8->Unknown14[widget->getMiscData()];
            func_001BC290();
        } else {
            func_001BC300(Unknown6D8->Unknown14[widget->getMiscData()]);
        }
        break;
    case cUIState::kONPREV:
        if (mpAccount) {
            BuddyMan::func_unknownInstance()->func_00261408();
            LobbyMan::mLobbyMan->func_0025B800();
            cFEStateNetAccountMem* popup =
                new ("cFEStateNetAccountMem", 0, 0) cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
            popup->miMiscData = 0x832;
            mpScreen->getEngine()->getStateStack()->pushPopup(popup);
        } else {
            func_001A8A40(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        }
        break;
    case cUIState::kONKEYBOARDEND:
        if (mpAccount) {
            Unknown6D8->Unknown00 = static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString;
            func_001BC290();
        } else {
            func_001BC300(static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
        }
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001DE868__23cFEStateCreateDuplicateP8cUIState);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::func_001DE868(cUIState* popup)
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
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    help->setOption(2, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BC290__23cFEStateCreateDuplicate);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::func_001BC290()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(0);
    popup->info.mtMessage.Data = GetHashValue32("kT_POPUP211Submitting");
    popup->info.mtMessage.eType = 3;
    popup->info.miMiscData = 0x820;
    popup->info.setReceivePrevCommand(false);
    func_001A9BC0(popup);
    LobbyMan::mLobbyMan->func_0025B9C8(&LobbyMan::mLobbyMan->Unknown260);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BC300__23cFEStateCreateDuplicatePCc);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::func_001BC300(const char* persona)
{
    if (static_cast<int>(strlen(persona)) < 3) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP220PersonaNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x814;
        func_001A9BC0(popup);
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(0);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP220SubmittingPersona");
        popup->info.mtMessage.eType = 3;
        popup->info.miMiscData = 0x815;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
        LobbyMan::mLobbyMan->func_0025D1B8(persona);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BC400__23cFEStateCreateDuplicate);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::func_001BC400()
{
    for (int i = 0; i < 4; i++) {
        char name[64];
        sprintf(name, "SelectName%d", i);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (text) {
            if (i < Unknown6D8->Unknown24) {
                text->setAsciiString(Unknown6D8->Unknown14[i]);
                text->setStatic(false);
            } else {
                text->setAsciiString("");
                text->setStatic(true);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001A8E40__23cFEStateCreateDuplicateiPv);
#ifdef SKIP_ASM
int cFEStateCreateDuplicate::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xCB: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(2);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP211Congratulations2"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        popup->info.miMiscData = 0x81F;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
        break;
    }
    case 0xD4:
        LobbyMan::mLobbyMan->func_00260F10();
    case 0xD6:
        func_001A8A40(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    case 0x102:
        if (static_cast<tUnknownPersonaReply*>(data)->Unknown08 == 0x6475706C) { // 'dupl'
            if (mPopup && (mPopup->miMiscData == 0x820 || mPopup->miMiscData == 0x815)) {
                mpEngine->getStateStack()->pop(1);
            }
            func_001BC400();
        } else {
            cFEStateNet::func_001A8E40(0x102, data);
        }
        break;
    default:
        return cFEStateNet::func_001A8E40(event, data);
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
        func_001BC818(popup, event);
        break;
    case 0x80E:
        func_001BC728(popup, event);
        break;
    case 0x82C:
        func_001BC990(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BC728__23cFEStateCreateDuplicateP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::func_001BC728(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x14: {
        cFEStateNet::onPopupEvent(popup, event);
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::func_00260F80();
        }
        if (!BuddyMan::mBuddyMan->func_00261460()) {
            BuddyMan::mBuddyMan->func_002613C8();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->func_0025B800();
        }
        BuddyMan::mBuddyMan->func_00261408();
        LobbyMan::mLobbyMan->func_0025B800();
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

INCLUDE_ASM("fe/festatenetcreate", func_001BC818__23cFEStateCreateDuplicateP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::func_001BC818(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF: {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cFEStateNetAccountMem* account = new ("cFEStateNetAccountMem", 0, 0)
            cFEStateNetAccountMem(mpEngine, this, 1, Unknown6D8->Unknown00, Unknown6D8->Unknown04);
        account->miMiscData = 0x82C;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case 0x10:
    case 0x14: {
        cFEStateNet::onPopupEvent(popup, event);
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP201Verify"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
        popup->info.miMiscData = 0x80E;
        func_001A9BC0(popup);
        LobbyMan::mLobbyMan->Unknown48 = static_cast<const char*>(Unknown6D8->Unknown00);
        LobbyMan::mLobbyMan->Unknown4C = static_cast<const char*>(Unknown6D8->Unknown04);
        LobbyMan::mLobbyMan->func_0025C610();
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

INCLUDE_ASM("fe/festatenetcreate", func_001BC990__23cFEStateCreateDuplicateP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::func_001BC990(cUIState* popup, unsigned int event)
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
            popup->info.setPopupType(2);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP204SaveAccount"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
            popup->info.miMiscData = 0x81F;
            popup->info.setDefaultOption(0);
            popup->info.setReceivePrevCommand(false);
            func_001A9BC0(popup);
        } else {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(1);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP201Verify"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
            popup->info.miMiscData = 0x80E;
            func_001A9BC0(popup);
            LobbyMan::mLobbyMan->Unknown48 = static_cast<const char*>(Unknown6D8->Unknown00);
            LobbyMan::mLobbyMan->Unknown4C = static_cast<const char*>(Unknown6D8->Unknown04);
            LobbyMan::mLobbyMan->func_0025C610();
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
    Unknown778 = 0;
    Unknown6D0 = 0;
    Unknown6D4 = 0;
    for (int i = 0; i < 10; i++) {
        Unknown6D8[i] = 0;
    }
    Unknown704 = 0;
    for (int j = 0; j < 4; j++) {
        Unknown708[j] = 0;
        Unknown718[j] = 0;
        Unknown730[j] = 0;
        Unknown740[j] = 0;
        Unknown750[j] = 0;
    }
    Unknown728 = 0;
    Unknown72C = 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onCreateScreen__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("231lobby_menu"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        func_001AA9B0();
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateSkip__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::updateSkip()
{
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::func_00260F80();
    }
    if (!BuddyMan::mBuddyMan->func_00261460()) {
        BuddyMan::mBuddyMan->func_002613C8();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->func_0025B800();
    }
    BuddyMan::mBuddyMan->func_00262768(1, 2, 0, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onGainTransition__17cFEStateLobbyMenub);
#ifdef SKIP_ASM
bool cFEStateLobbyMenu::onGainTransition(bool first)
{
    if (first) {
        updateSkip();
        Unknown760 = 0;
        func_001BE0A8();
        func_001BE720();
        func_001BE3A8(Unknown718[0]);
    } else if (Unknown760) {
        func_001BE0A8();
        if (Unknown764 < 4) {
            cUIListBox* list = Unknown708[Unknown764];
            if (Unknown768 >= list->mNumEntries) {
                Unknown768 = list->mNumEntries - 1;
            }
            list->setCurrentEntryByIndex(Unknown768);
        }
        Unknown6D4->setSelectedByIndex(Unknown764);
        func_001BE3A8(Unknown718[Unknown764]);
        func_001BE720();
        func_001BDF60(Unknown718[Unknown764]);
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
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("MenuRoomMenus")) {
        Unknown6D4 = static_cast<cUIMenu*>(widget);
    } else if (hashName == GetHashValue32("MenuPlayers")) {
        Unknown6D0 = static_cast<cUIMenu*>(widget);
        static_cast<cUIMenu*>(widget)->setInputMap(1);
        Unknown6D0->setFocus(true);
        Unknown6D0->setScrollableMenu(1);
        Unknown6D0->setWrap(false);
        Unknown6D0->setOrientation(cUIThing::kORIENTATION_VERTICAL);
    } else if (hashName == GetHashValue32("TextVoiceChannel")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_231VoiceChannel"));
    } else if (hashName == GetHashValue32("3inroom")) {
        Unknown704 = static_cast<cUIText*>(widget);
    } else if (hashName == GetHashValue32("TextCreateRoom")) {
        Unknown700 = static_cast<cUIText*>(widget);
        widget->setMiscData(4);
    } else if (hashName == GetHashValue32("PairBeginner")) {
        Unknown718[0] = widget;
        widget->setMiscData(0);
    } else if (hashName == GetHashValue32("PairVoice")) {
        Unknown718[1] = widget;
        widget->setMiscData(1);
    } else if (hashName == GetHashValue32("PairAdvanced")) {
        Unknown718[2] = widget;
        widget->setMiscData(2);
    } else if (hashName == GetHashValue32("PairExpert")) {
        Unknown718[3] = widget;
        widget->setMiscData(3);
    } else if (hashName == GetHashValue32("ArrowBeginner")) {
        Unknown730[0] = widget;
        widget->setVisible(true);
    } else if (hashName == GetHashValue32("ArrowVoice")) {
        Unknown730[1] = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("ArrowAdvanced")) {
        Unknown730[2] = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("ArrowElite")) {
        Unknown730[3] = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("player up")) {
        Unknown728 = widget;
    } else if (hashName == GetHashValue32("player down")) {
        Unknown72C = widget;
    } else if (hashName == GetHashValue32("ListBoxBeginnerChannel")) {
        Unknown708[0] = static_cast<cUIListBox*>(widget);
        widget->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
    } else if (hashName == GetHashValue32("ListBoxVoiceChannel")) {
        Unknown708[1] = static_cast<cUIListBox*>(widget);
        widget->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
    } else if (hashName == GetHashValue32("ListBoxAdvancedChannel")) {
        Unknown708[2] = static_cast<cUIListBox*>(widget);
        widget->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
    } else if (hashName == GetHashValue32("ListBoxExpertChannel")) {
        Unknown708[3] = static_cast<cUIListBox*>(widget);
        widget->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
    } else if (hashName == GetHashValue32("LockBeginner")) {
        Unknown740[0] = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("LockVoice")) {
        Unknown740[1] = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("LockAdvanced")) {
        Unknown740[2] = widget;
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("LockElite")) {
        Unknown740[3] = widget;
        widget->setVisible(false);
    } else {
        for (int i = 0; i < 10; i++) {
            char name[16];
            sprintf(name, "TextPlayer%d", i);
            if (hashName == GetHashValue32(name)) {
                Unknown6D8[i] = static_cast<cUIText*>(widget);
                widget->setMiscData(i);
                break;
            }
        }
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
            if (widget == Unknown708[i]) {
                Unknown750[i] = static_cast<cUIListBox*>(widget)->mCurrentEntry;
                Unknown778 = 0;
                Unknown774 = reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData());
                bool locked = LobbyMan::mLobbyMan->func_0025F180(Unknown774);
                Unknown740[i]->setVisible(locked);
                LobbyMan::mLobbyMan->func_0025D770(Unknown774);
                break;
            }
        }
        break;
    case cUIState::kONNEXT: {
        cUIListBox* list = 0;
        if (widget == Unknown700) {
            cFEStateNetCreateRoomPopup* popup =
                new ("cFEStateNetCreateRoomPopup", 0, 0) cFEStateNetCreateRoomPopup(mpEngine, this);
            popup->miMiscData = 0x823;
            mpScreen->getEngine()->getStateStack()->pushPopup(popup);
        }
        for (int i = 0; i < 4; i++) {
            if (widget == Unknown718[i]) {
                list = Unknown708[i];
                break;
            }
        }
        if (list && reinterpret_cast<int>(list->getCurrentEntryData()) != -1) {
            func_001BD460(reinterpret_cast<int>(list->getCurrentEntryData()), 0);
        }
        break;
    }
    case cUIState::kONPREV:
        func_001A8A40(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        break;
    case cUIState::kONOPTION: {
        Unknown760 = 1;
        int item = Unknown6D4->getSelected()->getMiscData();
        Unknown764 = item;
        if (item < 4) {
            Unknown768 = Unknown708[item]->mCurrentEntry;
        }
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
    case cUIState::kONMISC:
        if (mAttrState.mHasPopup == 0) {
            func_001A9B58();
        }
        break;
    case cUIState::kONKEYBOARDEND:
        func_001BD428();
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BD428__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BD428()
{
    if (Unknown69C->miMiscData == 8) {
        func_001BD540(Unknown0B80, static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BD460__17cFEStateLobbyMenuiPCc);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BD460(int room, const char* password)
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(0);
    popup->info.mtMessage.Data = GetHashValue32("kT_POPUP231EnteringRoom");
    popup->info.mtMessage.eType = 3;
    popup->info.setReceivePrevCommand(false);
    popup->info.miMiscData = 0x829;
    func_001A9BC0(popup);
    if (!password || !strlen(password)) {
        Unknown770 = 0;
        LobbyMan::mLobbyMan->func_0025D800(room, 0);
    } else {
        Unknown770 = 1;
        LobbyMan::mLobbyMan->func_0025D800(room, password);
    }
    Unknown0B80 = LobbyMan::mLobbyMan->func_0025F150(room);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BD540__17cFEStateLobbyMenuPCcT1);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BD540(const char* room, const char* password)
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(0);
    popup->info.mtMessage.Data = GetHashValue32("kT_POPUP231EnteringRoom");
    popup->info.mtMessage.eType = 3;
    popup->info.miMiscData = 0x829;
    popup->info.setReceivePrevCommand(false);
    func_001A9BC0(popup);
    if (!password || !strlen(password)) {
        Unknown770 = 0;
        LobbyMan::mLobbyMan->func_0025D860(room, 0);
    } else {
        Unknown770 = 1;
        LobbyMan::mLobbyMan->func_0025D860(room, password);
    }
    Unknown0B80 = room;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BD610__17cFEStateLobbyMenuPCcN21);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BD610(const char* name, const char* unknown, const char* password)
{
    if (!strlen(name)) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP231UniqueRoom"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x824;
        func_001A9BC0(popup);
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(0);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP231SubmittingCreateRoom");
        popup->info.mtMessage.eType = 3;
        popup->info.miMiscData = 0x828;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
        LobbyMan* lobby = LobbyMan::mLobbyMan;
        lobby->func_0025DAC0(unknown, name, strlen(password) ? password : 0);
    }
}
#endif

INCLUDE_RODATA("fe/festatenetcreate", D_00464FA8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464FC0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464FD8);

INCLUDE_ASM("fe/festatenetcreate", func_001A8E40__17cFEStateLobbyMenuiPv);
#ifdef SKIP_ASM
int cFEStateLobbyMenu::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xE0:
        func_001BE510(Unknown774);
        break;
    case 0xDF: {
        Unknown764 = Unknown6D4->getSelected()->mMiscData;
        if (Unknown764 < 4) {
            Unknown76C = Unknown708[Unknown764]->getCurrentAsciiText();
        }
        func_001BE0A8();
        func_001BE038();
        break;
    }
    case 0xDC:
    case 0xE4:
        func_001A8A40(new ("cFEStateChatRoom", 0, 0) cFEStateChatRoom(mpEngine));
        break;
    case 0x102:
        func_001BD848(event, data);
        break;
    default:
        return cFEStateNet::func_001A8E40(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BD848__17cFEStateLobbyMenuiPv);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BD848(int event, void* data)
{
    if (mAttrState.mHasPopup) {
        switch (mPopup->miMiscData) {
        case 0x828:
            func_001BDA88(data);
            break;
        case 0x829:
            func_001BD8C8(data);
            break;
        default:
            cFEStateNet::func_001A8E40(event, data);
            break;
        }
    } else {
        cFEStateNet::func_001A8E40(event, data);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BD8C8__17cFEStateLobbyMenuPv);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BD8C8(void* data)
{
    tUnknownPersonaReply* reply = static_cast<tUnknownPersonaReply*>(data);
    switch (reply->Unknown08) {
    case 0x66756C6C: // 'full'
    case 0x75726F6D: { // 'urom'
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP231InvalidRoom"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x82B;
        func_001A9BC0(popup);
        break;
    }
    case 0x70617373: // 'pass'
        if (!Unknown770) {
            const char* room = Unknown0B80;
            sprintf(Unknown780, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_POPUP231RoomPassword")),
                    room);
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(2);
            popup->info.setPopupMessage(Unknown780);
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_POPUP231EnterPassword"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_BTNCancel"));
            popup->info.miMiscData = 0x82A;
            func_001A9BC0(popup);
        } else {
            cFEStateNet::func_001A8E40(reply->Unknown00, data);
        }
        break;
    default:
        cFEStateNet::func_001A8E40(reply->Unknown00, data);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BDA88__17cFEStateLobbyMenuPv);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BDA88(void* data)
{
    tUnknownPersonaReply* reply = static_cast<tUnknownPersonaReply*>(data);
    switch (reply->Unknown08) {
    case 0x66756C6C: { // 'full'
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP231MaxRooms"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x825;
        func_001A9BC0(popup);
        break;
    }
    case 0x6475706C: { // 'dupl'
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP231AlreadyExists"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x826;
        func_001A9BC0(popup);
        break;
    }
    case 0x66696C74: { // 'filt'
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNProfanityRoom"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x827;
        func_001A9BC0(popup);
        break;
    }
    default:
        cFEStateNet::func_001A8E40(reply->Unknown00, data);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetMenu__17cFEStateLobbyMenuP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateLobbyMenu::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (menu == Unknown6D4) {
        if (event == cUIMenu::kSCROLLCHANGE) {
            func_001BDF60(menu->getSelected());
            func_001BE3A8(menu->getSelected());
        }
        return cUIThing::kDODEFAULT;
    }
    if (menu == Unknown6D0) {
        if (event == cUIMenu::kSCROLLUPDATE) {
            Unknown778 = item;
            func_001BE510(Unknown774);
        }
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetPair__17cFEStateLobbyMenuP7cUIPairUi);
#ifdef SKIP_ASM
// 22.68%: see docs/problematic_functions.md. Same behaviour; retail keeps a dead load of the list's entry count.
int cFEStateLobbyMenu::onWidgetPair(cUIPair* pair, unsigned int event)
{
    if (event == 1) {
        return 0x101;
    }
    if (event == 0) {
        for (int i = 0; i < 4; i++) {
            if (pair == Unknown718[i]) {
                if (Unknown708[i]->mNumEntries) {
                }
                return 0x101;
            }
        }
    }
    return 0x101;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BDCF8__17cFEStateLobbyMenuP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BDCF8(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cFEStateNetCreateRoomPopup* room = static_cast<cFEStateNetCreateRoomPopup*>(popup);
        func_001BD610(room->Unknown6DC, room->Unknown6E0, room->Unknown6E4);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BDD60__17cFEStateLobbyMenuP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BDD60(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        func_001A9150(0, GetHashValue32("kT_POPUP231EnterPassword"), "", 0, 8, 0x3F);
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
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
        func_001BDCF8(popup, event);
        break;
    case 0x82A:
        func_001BDD60(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001DE868__17cFEStateLobbyMenuP8cUIState);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(6);
    help->muiScreenName = GetHashValue32("kT_HELP231MainLobby");
    help->setDescription(0, GetHashValue32("kT_HELP231LobbyMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), 4);
    help->setOption(2, GetHashValue32("kT_HELP231ScrollUserList"), 8);
    help->setOption(3, GetHashValue32("kT_HELP231EnterRoom"), 0);
    help->setOption(4, GetHashValue32("kT_BTNEAMessenger"), 2);
    help->setOption(5, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BDF60__17cFEStateLobbyMenuP8cUIThing);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BDF60(cUIThing* pair)
{
    func_001BDFD8();
    for (int i = 0; i < 4; i++) {
        if (pair == Unknown718[i]) {
            Unknown730[i]->setVisible(true);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BDFD8__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BDFD8()
{
    for (int i = 0; i < 4; i++) {
        Unknown730[i]->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BE038__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BE038()
{
    for (unsigned int i = 0; i < 4; i++) {
        if (!(Unknown750[i] < Unknown708[i]->mNumEntries)) {
            Unknown750[i] = Unknown708[i]->mNumEntries - 1;
        }
        if (Unknown708[i]->mNumEntries) {
            Unknown708[i]->setCurrentEntryByIndex(Unknown750[i]);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BE0A8__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BE0A8()
{
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    int numRooms = lobby->func_0025F120();
    cBXString name;
    cBXString channel;
    cBXString room;
    int count[4]; // not cleared in retail
    for (int i = 0; i < 4; i++) {
        Unknown708[i]->deleteAllEntries();
    }
    for (int i = 0; i < numRooms; i++) {
        // The argument is the room's index; the declared parameter type is a guess.
        name = lobby->func_0025F150(i);
        int dot = name.find('.', 0);
        channel = name.left(dot);
        int last = name.length() - 1;
        room = name.right(last - dot);
        cUIListBox* list;
        int type;
        if (strcmp(channel, D_004A1A6C) == 0) {
            type = 0;
            list = Unknown708[0];
            count[0]++;
        } else if (strcmp(channel, D_004A1A68) == 0) {
            type = 1;
            list = Unknown708[1];
            count[1]++;
        } else if (strcmp(channel, D_004A1A64) == 0) {
            type = 2;
            list = Unknown708[2];
            count[2]++;
        } else if (strcmp(channel, D_004A1A60) == 0) {
            type = 3;
            list = Unknown708[3];
            count[3]++;
        } else {
            continue;
        }
        if (count[type] == 0) {
            bool locked = LobbyMan::mLobbyMan->func_0025F180(i);
            Unknown740[type]->setVisible(locked);
        }
        list->addEntryByAsciiString(room, reinterpret_cast<void*>(i));
        list->setStatic(false);
    }
    for (int i = 0; i < 4; i++) {
        if (count[i] == 0) {
            Unknown708[i]->addEntryByStringID(GetHashValue32("kT_231NoAvailableRooms"), reinterpret_cast<void*>(-1));
            Unknown708[i]->setStatic(true);
        }
    }
    func_001BE038();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BE3A8__17cFEStateLobbyMenuP8cUIThing);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BE3A8(cUIThing* pair)
{
    int room = -1;
    for (int i = 0; i < 4; i++) {
        if (pair == Unknown718[i]) {
            if (Unknown708[i]->mNumEntries) {
                room = reinterpret_cast<int>(Unknown708[i]->getCurrentEntryData());
                bool locked = LobbyMan::mLobbyMan->func_0025F180(room);
                Unknown740[i]->setVisible(locked);
            }
        } else {
            Unknown740[i]->setVisible(false);
        }
    }
    if (room != -1) {
        Unknown774 = room;
        Unknown778 = 0;
        func_001BE510(room);
        LobbyMan::mLobbyMan->func_0025D770(room);
    } else {
        unsigned short text[40];
        sprintf(text, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_231PlayersInRoom")), 0);
        Unknown704->setUnicodeString(text);
        func_001BE510(-1);
        LobbyMan::mLobbyMan->func_0025D770(-1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BE510__17cFEStateLobbyMenui);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BE510(int room)
{
    func_001BE540(room);
    func_001BE720();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BE540__17cFEStateLobbyMenui);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BE540(int room)
{
    if (room != -1) {
        LobbyMan* lobby = LobbyMan::mLobbyMan;
        Unknown77C = lobby->func_0025F1B0();
        unsigned short text[40];
        sprintf(text, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_231PlayersInRoom")), Unknown77C);
        Unknown704->setUnicodeString(text);
        unsigned char count = Unknown77C;
        Unknown6D0->mScrollItemNum = count;
        for (int i = 0; i < 10; i++) {
            int index = Unknown778 + i;
            if (index < Unknown77C) {
                Unknown6D8[i]->setAsciiString(lobby->func_0025F1E0(index, 0));
                Unknown6D8[i]->setMiscData(index);
                Unknown6D8[i]->setVisible(true);
                Unknown6D8[i]->setStatic(false);
            } else {
                Unknown6D8[i]->setVisible(false);
                Unknown6D8[i]->setStatic(true);
            }
        }
    } else {
        Unknown77C = 0;
        for (int i = 0; i < 10; i++) {
            Unknown6D8[i]->setVisible(false);
            Unknown6D8[i]->setStatic(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BE720__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::func_001BE720()
{
    if (Unknown778 == 0) {
        Unknown728->setVisible(false);
    } else {
        Unknown728->setVisible(true);
    }
    if (Unknown778 + 10 >= Unknown77C) {
        Unknown72C->setVisible(false);
    } else {
        Unknown72C->setVisible(true);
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
        Unknown6E0 = D_004A1A6C;
        Unknown6D8 = widget;
    } else if (hashName == GetHashValue32("EnterRoomName")) {
        static_cast<cUIText*>(widget)->setAsciiString("");
        Unknown6D0 = widget;
    } else if (hashName == GetHashValue32("EnterPassword")) {
        static_cast<cUIText*>(widget)->setAsciiString("");
        Unknown6D4 = widget;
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
    return 0x101;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", onWidgetEvent__26cFEStateNetCreateRoomPopupP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateNetCreateRoomPopup::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case 5:
        switch (widget->getMiscData()) {
        case 1:
            func_001A9150(static_cast<cUIText*>(Unknown6D0), GetHashValue32("kT_POPUP231NewRoom"), Unknown6DC, false, 1, 8);
            static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            break;
        case 2:
            func_001A9150(static_cast<cUIText*>(Unknown6D4), GetHashValue32("kT_POPUP231AddPassword"), Unknown6E4, false, 2, 8);
            static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            break;
        case 3:
            if (func_001BEC78()) {
                mpParentState->onPopupEvent(this, 0xF);
            }
            break;
        }
        break;
    case 6:
        mpParentState->onPopupEvent(this, 0x14);
        break;
    case 9:
        if (widget == Unknown6D8) {
            switch (reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData())) {
            case 0:
                Unknown6E0 = D_004A1A60;
                break;
            case 1:
                Unknown6E0 = D_004A1A64;
                break;
            case 2:
                Unknown6E0 = D_004A1A6C;
                break;
            case 3:
                Unknown6E0 = D_004A1A68;
                break;
            }
        }
        break;
    case 0xD:
        switch (Unknown69C->miMiscData) {
        case 1:
            Unknown6DC = static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString;
            static_cast<cUIText*>(Unknown6D0)->setAsciiString(Unknown6DC);
            break;
        case 2:
            Unknown6E4 = static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString;
            static_cast<cUIText*>(Unknown6D4)->setAsciiString(Unknown6E4);
            break;
        }
        // fall through
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BEC78__26cFEStateNetCreateRoomPopup);
#ifdef SKIP_ASM
bool cFEStateNetCreateRoomPopup::func_001BEC78()
{
    if (!strlen(Unknown6DC)) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP231UniqueRoom"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.setLayerOffset(3);
        popup->info.miMiscData = 0x847;
        func_001A9BC0(popup);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001A8E40__26cFEStateNetCreateRoomPopupiPv);
#ifdef SKIP_ASM
int cFEStateNetCreateRoomPopup::func_001A8E40(int event, void* data)
{
    return mpParentState->handleEvent(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001DE868__26cFEStateNetCreateRoomPopupP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetCreateRoomPopup::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP232CreateRoom");
    help->setDescription(0, GetHashValue32("kT_HELP232CreateRoomMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), 4);
    help->setOption(2, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    help->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", __13cFEStateLoginP9cUIEngine);
#ifdef SKIP_ASM
cFEStateLogin::cFEStateLogin(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    mHashName = 0x33;
    Unknown6D0 = 0;
    Unknown6A8 = 0;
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
        usprintf(text, D_004A1BF8, label, D_00536760);
        static_cast<cUIText*>(widget)->setUnicodeString(text);
        widget->setVisible(true);
        if (!strlen(D_00536760)) {
            static_cast<cUIText*>(widget)->setUseStaticColour(true);
            widget->setStatic(true);
            widget->setVisible(false);
        }
    } else if (widget->getHashName() == GetHashValue32("1rectangle")) {
        if (!strlen(D_00536760)) {
            widget->setVisible(false);
        } else {
            widget->setVisible(true);
        }
    } else if (widget->getHashName() == GetHashValue32("4rectangle")) {
        if (!strlen(D_00536760)) {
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
        usprintf(text, D_004A1BF8, label, D_00536760);
        static_cast<cUIText*>(widget)->setUnicodeString(text);
        widget->setVisible(true);
        if (!strlen(D_00536760)) {
            static_cast<cUIText*>(widget)->setUseStaticColour(true);
            widget->setStatic(true);
            widget->setVisible(false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001A8E40__13cFEStateLoginiPv);
#ifdef SKIP_ASM
int cFEStateLogin::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xC8: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP201Verify"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
        popup->info.miMiscData = 0x80E;
        func_001A9BC0(popup);
        break;
    }
    case 0xC9:
        LobbyMan::mLobbyMan->Unknown48 = D_00536760;
        LobbyMan::mLobbyMan->Unknown4C = D_00536760 + 0x11;
        LobbyMan::mLobbyMan->func_0025C610();
        break;
    case 0xD4:
        func_001A8A40(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    default:
        return cFEStateNet::func_001A8E40(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BF378__13cFEStateLoginP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateLogin::func_001BF378(cUIState* popup, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::func_00260F80();
        }
        if (!BuddyMan::mBuddyMan->func_00261460()) {
            BuddyMan::mBuddyMan->func_002613C8();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->func_0025B800();
        }
        BuddyMan::mBuddyMan->func_00261408();
        LobbyMan::mLobbyMan->func_0025B800();
        cFEStateNet::onPopupEvent(popup, event);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BF438__13cFEStateLoginP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateLogin::func_001BF438(cUIState* popup, unsigned int event)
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

INCLUDE_ASM("fe/festatenetcreate", func_001BF5A8__13cFEStateLoginP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateLogin::func_001BF5A8(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
        Unknown6B0 = 1;
        if (func_001A8A40(new ("cFEStateNetConfig", 0, 0) cFEStateNetConfig(mpEngine))) {
            if (!BuddyMan::mBuddyMan) {
                BuddyMan::func_00260F80();
            }
            if (!BuddyMan::mBuddyMan->func_00261460()) {
                BuddyMan::mBuddyMan->func_002613C8();
            }
            if (!BuddyMan::mBuddyMan) {
                LobbyMan::mLobbyMan->func_0025B800();
            }
            BuddyMan::mBuddyMan->func_00261408();
            LobbyMan::mLobbyMan->func_0025B800();
            func_002591B8()->func_002636F0(0);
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
        func_001BF378(popup, event);
        break;
    case 0x82C:
        func_001BF438(popup, event);
        break;
    case 0x848:
        func_001BF5A8(popup, event);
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
    case 5:
        switch (widget->getMiscData()) {
        case 0:
            LobbyMan::mLobbyMan->Unknown48 = static_cast<const char*>(SSXApp->UserName);
            LobbyMan::mLobbyMan->Unknown4C = static_cast<const char*>(SSXApp->Password);
            LobbyMan::mLobbyMan->func_0025B6D8(0);
            break;
        case 2:
            func_001A8A40(new ("cFEStateCreateStep1", 0, 0) cFEStateCreateStep1(mpEngine, reinterpret_cast<void*>(1)));
            break;
        case 1:
            func_001A8A40(new ("cFEUseExistingAccount", 0, 0) cFEUseExistingAccount(mpEngine));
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
    case 6: {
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
        info.setPopupType(2);
        info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        info.setDefaultOption(1);
        info.miMiscData = 0x848;
        func_001A9BC0(popup);
        break;
    }
    case 8: {
        cFEStateOnlineAgreement* agreement = new ("cFEStateOnlineAgreement", 0x100, 0) cFEStateOnlineAgreement(mpEngine);
        agreement->miMiscData = 0x12;
        func_001A8A40(agreement);
        break;
    }
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001DE868__13cFEStateLoginP8cUIState);
#ifdef SKIP_ASM
void cFEStateLogin::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP201SelectLoginType");
    help->setDescription(0, GetHashValue32("kT_HELP201SelectLoginTypeMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    help->setOption(2, GetHashValue32("kT_HELPCmnPrevious"), 1);
    help->setOption(3, GetHashValue32("kT_HELPCmnMembershipAgreement"), 2);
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
    if (!LobbyMan::mLobbyMan->Unknown00) {
        func_001A9930();
    }
    if (cGameComm::mGameComm) {
        cGameComm::destroy();
    }
    cAudioInterface::bxAudio()->func_0028F140(1);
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

INCLUDE_ASM("fe/festatenetcreate", func_001DE868__22cFEStateOnlineMainMenuP8cUIState);
#ifdef SKIP_ASM
void cFEStateOnlineMainMenu::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP230OnlineMainMenu");
    help->setDescription(0, GetHashValue32("kT_HELP230OnlineMainMenuMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    help->setOption(2, GetHashValue32("kT_BTNEAMessenger"), 2);
    help->setOption(3, GetHashValue32("kT_HELP230ReturnToMainMenu"), 1);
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
