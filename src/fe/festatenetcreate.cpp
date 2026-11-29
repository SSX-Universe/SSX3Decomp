#include "common.h"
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

INCLUDE_RODATA("fe/festatenetcreate", D_004644A8);

INCLUDE_RODATA("fe/festatenetcreate", D_004644C0);

INCLUDE_RODATA("fe/festatenetcreate", D_004644D8);

INCLUDE_RODATA("fe/festatenetcreate", D_004644F0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464508);

INCLUDE_ASM("fe/festatenetcreate", func_001B7E40);

INCLUDE_RODATA("fe/festatenetcreate", D_00464588);

INCLUDE_ASM("fe/festatenetcreate", func_001B8238);

INCLUDE_RODATA("fe/festatenetcreate", D_00464608);

INCLUDE_RODATA("fe/festatenetcreate", D_00464628);

INCLUDE_RODATA("fe/festatenetcreate", D_00464640);

INCLUDE_ASM("fe/festatenetcreate", func_001B83C0);

INCLUDE_ASM("fe/festatenetcreate", func_001B84D8);

INCLUDE_ASM("fe/festatenetcreate", func_001B8860);

INCLUDE_ASM("fe/festatenetcreate", func_001B8890);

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
        mpAccount = &D_004A3028->Unknown260;
    } else {
        mpAccount = &D_004A3028->Unknown2B0;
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

INCLUDE_ASM("fe/festatenetcreate", func_001B8A08);

INCLUDE_ASM("fe/festatenetcreate", func_001B8AA0);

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

INCLUDE_ASM("fe/festatenetcreate", func_001B8C38);

INCLUDE_ASM("fe/festatenetcreate", func_001B9088);

INCLUDE_ASM("fe/festatenetcreate", func_001B91C8__19cFEStateCreateStep1P8cUIStateUi);

INCLUDE_RODATA("fe/festatenetcreate", D_004648A8);

INCLUDE_RODATA("fe/festatenetcreate", D_004648C8);

INCLUDE_RODATA("fe/festatenetcreate", D_004648E0);

INCLUDE_RODATA("fe/festatenetcreate", D_004648F8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464910);

INCLUDE_RODATA("fe/festatenetcreate", D_00464930);

INCLUDE_ASM("fe/festatenetcreate", func_001B92C8__19cFEStateCreateStep1P8cUIStateUi);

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

INCLUDE_ASM("fe/festatenetcreate", func_001B9820);

INCLUDE_ASM("fe/festatenetcreate", func_001B9950__19cFEStateCreateStep1P7cUITextPCc);

INCLUDE_ASM("fe/festatenetcreate", func_001B9B18__19cFEStateCreateStep1);

INCLUDE_ASM("fe/festatenetcreate", func_001B9CD8);

INCLUDE_ASM("fe/festatenetcreate", func_001B9D68__19cFEStateCreateStep1);

INCLUDE_ASM("fe/festatenetcreate", func_001B9F68);

INCLUDE_ASM("fe/festatenetcreate", func_001B9FA0__19cFEStateCreateStep1);

INCLUDE_ASM("fe/festatenetcreate", func_001BA110__19cFEStateCreateStep1);

INCLUDE_ASM("fe/festatenetcreate", func_001BA178);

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

INCLUDE_ASM("fe/festatenetcreate", func_001BA280);

INCLUDE_ASM("fe/festatenetcreate", func_001BA358);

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
    mpAccount = &D_004A3028->Unknown260;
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

INCLUDE_ASM("fe/festatenetcreate", func_001BA500);

INCLUDE_ASM("fe/festatenetcreate", func_001BA618);

INCLUDE_ASM("fe/festatenetcreate", func_001BA8B8);

INCLUDE_ASM("fe/festatenetcreate", func_001BA9F8__19cFEStateCreateStep2i);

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

INCLUDE_ASM("fe/festatenetcreate", func_001BAA88);

INCLUDE_ASM("fe/festatenetcreate", func_001BAB28);

INCLUDE_ASM("fe/festatenetcreate", func_001BAC90);

INCLUDE_ASM("fe/festatenetcreate", func_001BADE8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464AD0);

INCLUDE_ASM("fe/festatenetcreate", func_001BAED8);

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

INCLUDE_ASM("fe/festatenetcreate", func_001BB158);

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

INCLUDE_ASM("fe/festatenetcreate", func_001BB520);

INCLUDE_ASM("fe/festatenetcreate", func_001BB5D0);

INCLUDE_ASM("fe/festatenetcreate", func_001BB798);

INCLUDE_ASM("fe/festatenetcreate", func_001BB840);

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
        int days = 28;
        if (func_001BB968(year)) {
            days = 29;
        }
        return days;
    }
    if (month >= 8) {
        month++;
    }
    int days = 30;
    if (month % 2 == 1) {
        days = 31;
    }
    return days;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BBA18);

INCLUDE_ASM("fe/festatenetcreate", func_001BBAA8);

INCLUDE_ASM("fe/festatenetcreate", func_001BBAC8__19cFEStateCreateStep2i);

INCLUDE_ASM("fe/festatenetcreate", func_001BBC40);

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
    Unknown6D8 = &D_004A3028->Unknown260;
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

INCLUDE_ASM("fe/festatenetcreate", func_001BBE00);

INCLUDE_ASM("fe/festatenetcreate", func_001BBF18);

INCLUDE_ASM("fe/festatenetcreate", func_001BC190);

INCLUDE_ASM("fe/festatenetcreate", func_001BC290__23cFEStateCreateDuplicate);
#ifdef SKIP_ASM
void cFEStateCreateDuplicate::func_001BC290()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(0);
    popup->info.setPopupMessage(GetHashValue32("kT_POPUP211Submitting"));
    popup->info.miMiscData = 0x820;
    popup->info.setReceivePrevCommand(false);
    func_001A9BC0(popup);
    D_004A3028->func_0025B9C8(&D_004A3028->Unknown260);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BC300);

INCLUDE_ASM("fe/festatenetcreate", func_001BC400__23cFEStateCreateDuplicate);

INCLUDE_ASM("fe/festatenetcreate", func_001BC4F0);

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

INCLUDE_ASM("fe/festatenetcreate", func_001BC818__23cFEStateCreateDuplicateP8cUIStateUi);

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

INCLUDE_ASM("fe/festatenetcreate", __17cFEStateLobbyMenuP9cUIEngine);

INCLUDE_ASM("fe/festatenetcreate", onCreateScreen__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("231lobby_menu"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    func_001AA9B0();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", updateSkip__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::updateSkip()
{
    if (!D_004A3328) {
        BuddyMan::func_00260F80();
    }
    if (!D_004A3328->func_00261460()) {
        D_004A3328->func_002613C8();
    }
    if (!D_004A3328) {
        D_004A3028->func_0025B800();
    }
    D_004A3328->func_00262768(1, 2, 0, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BCD18);

INCLUDE_ASM("fe/festatenetcreate", onUpdate__17cFEStateLobbyMenu);
#ifdef SKIP_ASM
void cFEStateLobbyMenu::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BCE38);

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

INCLUDE_ASM("fe/festatenetcreate", func_001BD1B8);

INCLUDE_ASM("fe/festatenetcreate", func_001BD428);

INCLUDE_ASM("fe/festatenetcreate", func_001BD460);

INCLUDE_ASM("fe/festatenetcreate", func_001BD540);

INCLUDE_ASM("fe/festatenetcreate", func_001BD610);

INCLUDE_RODATA("fe/festatenetcreate", D_00464FA8);

INCLUDE_RODATA("fe/festatenetcreate", D_00464FC0);

INCLUDE_RODATA("fe/festatenetcreate", D_00464FD8);

INCLUDE_ASM("fe/festatenetcreate", func_001BD738);

INCLUDE_ASM("fe/festatenetcreate", func_001BD848);

INCLUDE_ASM("fe/festatenetcreate", func_001BD8C8);

INCLUDE_ASM("fe/festatenetcreate", func_001BDA88);

INCLUDE_ASM("fe/festatenetcreate", func_001BDC18);

INCLUDE_ASM("fe/festatenetcreate", func_001BDCA0);

INCLUDE_ASM("fe/festatenetcreate", func_001BDCF8);

INCLUDE_ASM("fe/festatenetcreate", func_001BDD60);

INCLUDE_ASM("fe/festatenetcreate", func_001BDDE8);

INCLUDE_ASM("fe/festatenetcreate", func_001BDE48);

INCLUDE_ASM("fe/festatenetcreate", func_001BDF60);

INCLUDE_ASM("fe/festatenetcreate", func_001BDFD8);

INCLUDE_ASM("fe/festatenetcreate", func_001BE038);

INCLUDE_ASM("fe/festatenetcreate", func_001BE0A8);

INCLUDE_ASM("fe/festatenetcreate", func_001BE3A8);

INCLUDE_ASM("fe/festatenetcreate", func_001BE510);

INCLUDE_ASM("fe/festatenetcreate", func_001BE540);

INCLUDE_ASM("fe/festatenetcreate", func_001BE720);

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

INCLUDE_ASM("fe/festatenetcreate", func_001BE8B0);

INCLUDE_ASM("fe/festatenetcreate", onWidgetPair__26cFEStateNetCreateRoomPopupP7cUIPairUi);
#ifdef SKIP_ASM
int cFEStateNetCreateRoomPopup::onWidgetPair(cUIPair* pair, unsigned int event)
{
    return 0x101;
}
#endif

INCLUDE_ASM("fe/festatenetcreate", func_001BEA38);

INCLUDE_ASM("fe/festatenetcreate", func_001BEC78);

INCLUDE_ASM("fe/festatenetcreate", func_001BED28);

INCLUDE_ASM("fe/festatenetcreate", func_001BED58);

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

INCLUDE_ASM("fe/festatenetcreate", func_001BEF60);

INCLUDE_ASM("fe/festatenetcreate", func_001BF228);

INCLUDE_ASM("fe/festatenetcreate", func_001BF378);

INCLUDE_ASM("fe/festatenetcreate", func_001BF438);

INCLUDE_ASM("fe/festatenetcreate", func_001BF5A8);

INCLUDE_ASM("fe/festatenetcreate", func_001BF6C0);

INCLUDE_ASM("fe/festatenetcreate", func_001BF758);

INCLUDE_ASM("fe/festatenetcreate", func_001BFAE0);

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
    if (!D_004A3028->Unknown00) {
        func_001A9930();
    }
    if (cGameComm::instance) {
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

INCLUDE_ASM("fe/festatenetcreate", func_001BFCC0);

INCLUDE_ASM("fe/festatenetcreate", func_001BFD98);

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
