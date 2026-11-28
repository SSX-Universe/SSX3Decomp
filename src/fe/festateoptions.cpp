#include "common.h"
#include "bx/hashname.h"
#include "bx/memman.h"
#include "fe/felocale.h"
#include "fe/fepopup.h"
#include "fe/festateoptions.h"
#include "main/ssxapp.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"
#include "ui/uilistbox.h"

INCLUDE_ASM("fe/festateoptions", func_00187D38);

INCLUDE_ASM("fe/festateoptions", func_001887A0);

INCLUDE_ASM("fe/festateoptions", onCreateScreen__15cFEStateOptions);
#ifdef SKIP_ASM
void cFEStateOptions::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("18options"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    mbToSaveOptionScreen = false;
    mbLetFrameGo = true;
}
#endif

INCLUDE_ASM("fe/festateoptions", func_00188870);

INCLUDE_ASM("fe/festateoptions", func_00188980);

INCLUDE_ASM("fe/festateoptions", func_00188C58);

INCLUDE_ASM("fe/festateoptions", func_00188C68);

INCLUDE_ASM("fe/festateoptions", func_00188D08);

INCLUDE_ASM("fe/festateoptions", func_00188E58);

INCLUDE_ASM("fe/festateoptions", func_00188EE8);

INCLUDE_ASM("fe/festateoptions", cFEStateOptionsGame_onCreateScreen);

INCLUDE_ASM("fe/festateoptions", func_001895F0);

INCLUDE_ASM("fe/festateoptions", func_00189610);

INCLUDE_ASM("fe/festateoptions", func_00189958);

INCLUDE_ASM("fe/festateoptions", func_00189970);

INCLUDE_ASM("fe/festateoptions", cFEStateOptionsGame_onWidgetEvent);

INCLUDE_ASM("fe/festateoptions", func_00189D60);

INCLUDE_ASM("fe/festateoptions", func_0018A258);

INCLUDE_ASM("fe/festateoptions", onCreateScreen__20cFEStateOptionsSound);
#ifdef SKIP_ASM
// The in-game widgets (and item 7) are only there when D_004A1A70 is 1; otherwise the front-end ones.
void cFEStateOptionsSound::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("141advsettings"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    updateWidget();

    bool inGame = D_004A1A70 == 1;
    cUIThing* onGroup = mpScreen->getObjectByHashName(GetHashValue32("ongroup"));
    if (onGroup) {
        onGroup->setVisible(inGame);
    }
    cUIThing* feGroup = mpScreen->getObjectByHashName(GetHashValue32("fegroup"));
    if (feGroup) {
        feGroup->setVisible(!inGame);
    }
    cUIThing* item = mpScreen->getObjectByHashName(GetHashValue32("7"));
    if (item) {
        item->setVisible(inGame);
        item->setStatic(!inGame);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", func_0018A3D8);

INCLUDE_ASM("fe/festateoptions", func_0018A870);

INCLUDE_ASM("fe/festateoptions", func_0018A890);

INCLUDE_ASM("fe/festateoptions", func_0018A8C0);

INCLUDE_ASM("fe/festateoptions", func_0018A8D0);

INCLUDE_ASM("fe/festateoptions", updateWidget__20cFEStateOptionsSound);

INCLUDE_ASM("fe/festateoptions", func_0018BEF8);

INCLUDE_ASM("fe/festateoptions", func_0018C0E8);

INCLUDE_ASM("fe/festateoptions", func_0018C128);

INCLUDE_ASM("fe/festateoptions", func_0018C198);

INCLUDE_ASM("fe/festateoptions", func_0018C1B8);

INCLUDE_ASM("fe/festateoptions", func_0018C270);

INCLUDE_ASM("fe/festateoptions", func_0018C2A0);

INCLUDE_ASM("fe/festateoptions", func_0018C478);

INCLUDE_ASM("fe/festateoptions", func_0018C658);

INCLUDE_ASM("fe/festateoptions", onCreateScreen__25cFEStateOptionsController);
#ifdef SKIP_ASM
// Fills the two off/on lists and the two preset lists.
void cFEStateOptionsController::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("22control"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    mTimer[1] = 0;
    mTimer[0] = 0;
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("1lb")));
    if (list) {
        list->addEntryByStringID(GetHashValue32("kT_CMNOff"), 0);
        list->addEntryByStringID(GetHashValue32("kT_CMNOn"), reinterpret_cast<void*>(1));
    }
    list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("2lb")));
    if (list) {
        list->addEntryByStringID(GetHashValue32("kT_CMNOff"), 0);
        list->addEntryByStringID(GetHashValue32("kT_CMNOn"), reinterpret_cast<void*>(1));
    }
    list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("3lb")));
    if (list) {
        list->addEntryByStringID(GetHashValue32("kT_20PresetDefault"), 0);
        list->addEntryByStringID(GetHashValue32("kT_OVRCMNPro"), reinterpret_cast<void*>(1));
    }
    list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("4lb")));
    if (list) {
        list->addEntryByStringID(GetHashValue32("kT_20PresetDefault"), 0);
        list->addEntryByStringID(GetHashValue32("kT_OVRCMNPro"), reinterpret_cast<void*>(1));
    }
    func_0018D108(0, 0.0f, 0.0f);
    func_0018D108(1, 0.0f, 0.0f);
    func_0018CDC0();
}
#endif

INCLUDE_ASM("fe/festateoptions", func_0018C8B8);

INCLUDE_ASM("fe/festateoptions", func_0018C910);

INCLUDE_ASM("fe/festateoptions", func_0018CA10);

INCLUDE_ASM("fe/festateoptions", func_0018CCE0);

INCLUDE_ASM("fe/festateoptions", func_0018CDB0);

INCLUDE_ASM("fe/festateoptions", func_0018CDC0__25cFEStateOptionsController);

INCLUDE_ASM("fe/festateoptions", func_0018CF50);

INCLUDE_ASM("fe/festateoptions", func_0018D058);

INCLUDE_ASM("fe/festateoptions", func_0018D108__25cFEStateOptionsControlleriff);

INCLUDE_RODATA("fe/festateoptions", D_0045DD30);

INCLUDE_RODATA("fe/festateoptions", D_0045DD40);

INCLUDE_RODATA("fe/festateoptions", D_0045DD50);

INCLUDE_RODATA("fe/festateoptions", D_0045DD68);

INCLUDE_RODATA("fe/festateoptions", D_0045DD90);

INCLUDE_RODATA("fe/festateoptions", D_0045DDA0);

INCLUDE_RODATA("fe/festateoptions", D_0045DDB8);

INCLUDE_RODATA("fe/festateoptions", D_0045DDC8);

INCLUDE_RODATA("fe/festateoptions", D_0045DDD8);

INCLUDE_RODATA("fe/festateoptions", D_0045DDF0);

INCLUDE_RODATA("fe/festateoptions", D_0045DE00);

INCLUDE_RODATA("fe/festateoptions", D_0045DE10);

INCLUDE_RODATA("fe/festateoptions", D_0045DE20);

INCLUDE_RODATA("fe/festateoptions", D_0045DE30);

INCLUDE_RODATA("fe/festateoptions", D_0045DE40);

INCLUDE_RODATA("fe/festateoptions", D_0045DE50);

INCLUDE_RODATA("fe/festateoptions", D_0045DE60);

INCLUDE_RODATA("fe/festateoptions", D_0045DE70);

INCLUDE_RODATA("fe/festateoptions", D_0045DE88);

INCLUDE_RODATA("fe/festateoptions", D_0045DEA0);

INCLUDE_RODATA("fe/festateoptions", D_0045DEB0);

INCLUDE_RODATA("fe/festateoptions", D_0045DEC0);

INCLUDE_RODATA("fe/festateoptions", D_0045DED0);

INCLUDE_RODATA("fe/festateoptions", D_0045DEE0);

INCLUDE_RODATA("fe/festateoptions", D_0045DEF0);

INCLUDE_RODATA("fe/festateoptions", D_0045DF00);

INCLUDE_RODATA("fe/festateoptions", D_0045DF10);

INCLUDE_RODATA("fe/festateoptions", D_0045DF20);

INCLUDE_RODATA("fe/festateoptions", D_0045DF30);

INCLUDE_RODATA("fe/festateoptions", D_0045DF40);

INCLUDE_RODATA("fe/festateoptions", D_0045DF50);

INCLUDE_RODATA("fe/festateoptions", D_0045DF68);

INCLUDE_RODATA("fe/festateoptions", D_0045DF88);

INCLUDE_RODATA("fe/festateoptions", D_0045DFA0);

INCLUDE_RODATA("fe/festateoptions", D_0045DFC0);

INCLUDE_RODATA("fe/festateoptions", D_0045DFD0);

INCLUDE_RODATA("fe/festateoptions", D_0045DFE8);

INCLUDE_RODATA("fe/festateoptions", D_0045E000);

INCLUDE_RODATA("fe/festateoptions", D_0045E018);

INCLUDE_RODATA("fe/festateoptions", D_0045E028);

INCLUDE_RODATA("fe/festateoptions", D_0045E038);

INCLUDE_RODATA("fe/festateoptions", D_0045E068);

INCLUDE_RODATA("fe/festateoptions", D_0045E078);

INCLUDE_RODATA("fe/festateoptions", D_0045E090);

INCLUDE_RODATA("fe/festateoptions", D_0045E0A0);

INCLUDE_RODATA("fe/festateoptions", D_0045E0B0);

INCLUDE_ASM("fe/festateoptions", func_0018D240);

INCLUDE_ASM("fe/festateoptions", onCreateScreen__23cFEStateOptionsSaveLoad);
#ifdef SKIP_ASM
void cFEStateOptionsSaveLoad::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("25saveload"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetCreate__23cFEStateOptionsSaveLoadP8cUIThing);
#ifdef SKIP_ASM
// Tags each menu item with what it does.
void cFEStateOptionsSaveLoad::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("1saveoptions")) {
        widget->setMiscData(0);
    } else if (widget->getHashName() == GetHashValue32("2loadoptions")) {
        widget->setMiscData(2);
    } else if (widget->getHashName() == GetHashValue32("3loadreplay")) {
        widget->setMiscData(1);
    } else if (widget->getHashName() == GetHashValue32("4new game")) {
        widget->setMiscData(3);
    } else if (widget->getHashName() == GetHashValue32("3")) {
        widget->setMiscData(0x300);
    } else if (widget->getHashName() == GetHashValue32("2")) {
        widget->setMiscData(0x200);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", func_0018D3C0);

INCLUDE_ASM("fe/festateoptions", func_0018D438);

INCLUDE_ASM("fe/festateoptions", func_0018D460);

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__23cFEStateOptionsSaveLoadP8cUIThingUi);
#ifdef SKIP_ASM
// 98.33%: the getStringByHash register pattern (see docs/problematic_functions.md).
// Choosing "new game" asks for confirmation; anything else moves to the state the front end gives.
void cFEStateOptionsSaveLoad::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case 5: {
        unsigned int action = widget->getMiscData();
        widget->setMiscData(3);
        if (action == 3) {
            mCurrentCtrl = cUIState::mCurrentCtrl;
            unsigned short* message = SSXApp->getFELocale()->getString("kT_HELPCreateNewFilePrompt");
            cFEPopupConfirm* popup = new ("cFEPopupConfirm", 0x100, 0)
                cFEPopupConfirm(getEngine(), this, message, false, false, 0, false, false);
            popup->setDefaultButton(1);
            popup->miMiscData = 0;
            getEngine()->getStateStack()->pushPopup(popup);
        } else {
            if (action > 3) {
                action |= 1 << cUIState::mCurrentCtrl;
            }
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, action);
            if (next != 0) {
                getEngine()->getStateStack()->push(next);
            }
        }
        break;
    }
    case 6: {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", func_0018D7F0);

INCLUDE_ASM("fe/festateoptions", cFEStateOptionsDeviceSelect_onCreateScreen);

INCLUDE_ASM("fe/festateoptions", func_0018DDD0);

INCLUDE_ASM("fe/festateoptions", func_0018DEA0);

INCLUDE_ASM("fe/festateoptions", func_0018E178);

INCLUDE_ASM("fe/festateoptions", func_0018E2C0);

INCLUDE_ASM("fe/festateoptions", func_0018E368);

INCLUDE_ASM("fe/festateoptions", func_0018E478);

INCLUDE_ASM("fe/festateoptions", func_0018E510);

