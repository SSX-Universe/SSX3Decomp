#include "common.h"
#include "bx/hashname.h"
#include "bx/memman.h"
#include "fe/felocale.h"
#include "fe/fepopup.h"
#include "fe/festateoptions.h"
#include "fe/ovstatepause.h"
#include "ui/uiinput.h"
#include "fe/feflowstate.h"
#include "main/ssxapp.h"
#include "main/memcard.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"
#include "ui/uilistbox.h"

INCLUDE_ASM("fe/festateoptions", func_00187D38);

INCLUDE_ASM("fe/festateoptions", __15cFEStateOptionsP9cUIEngineb);
#ifdef SKIP_ASM
cFEStateOptions::cFEStateOptions(cUIEngine* engine, bool resetSelection) : cFEState(engine)
{
    setHashName(0x18);
    if (resetSelection) {
        gFlowState.setValue(0x18, 0);
    }
}
#endif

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

INCLUDE_ASM("fe/festateoptions", onWidgetCreate__15cFEStateOptionsP8cUIThing);

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__15cFEStateOptionsP8cUIThingUi);

INCLUDE_ASM("fe/festateoptions", onInputBegin__15cFEStateOptionsP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateOptions::onInputBegin(cUIInput* input)
{
    D_004A3484 = input->mPadNum;
    return false;
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__15cFEStateOptionsP7cUIMenuUiUi);

INCLUDE_ASM("fe/festateoptions", onPopupEvent__15cFEStateOptionsP8cUIStateUi);

INCLUDE_ASM("fe/festateoptions", func_00188E58);

INCLUDE_ASM("fe/festateoptions", __19cFEStateOptionsGameP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOptionsGame::cFEStateOptionsGame(cUIEngine* engine) : cUIState(engine)
{
    setHashName(0x1C);
}
#endif

INCLUDE_ASM("fe/festateoptions", cFEStateOptionsGame_onCreateScreen);

INCLUDE_ASM("fe/festateoptions", onGainFocus__19cFEStateOptionsGameP8cUIState);
#ifdef SKIP_ASM
void cFEStateOptionsGame::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festateoptions", onPopupEvent__19cFEStateOptionsGameP8cUIStateUi);

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__19cFEStateOptionsGameP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOptionsGame::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case 9:
        return 0x100;
    default:
        return 0x101;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetPair__19cFEStateOptionsGameP7cUIPairUi);
#ifdef SKIP_ASM
int cFEStateOptionsGame::onWidgetPair(cUIPair* pair, unsigned int message)
{
    return message ? 0x100 : 0;
}
#endif

INCLUDE_ASM("fe/festateoptions", cFEStateOptionsGame_onWidgetEvent);

INCLUDE_ASM("fe/festateoptions", func_00189D60);

INCLUDE_ASM("fe/festateoptions", __20cFEStateOptionsSoundP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOptionsSound::cFEStateOptionsSound(cUIEngine* engine) : cUIState(engine)
{
    setHashName(0x1D);
    D_004A14D4 = 0;
}
#endif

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

INCLUDE_ASM("fe/festateoptions", onPopupEvent__20cFEStateOptionsSoundP8cUIStateUi);

INCLUDE_ASM("fe/festateoptions", onGainFocus__20cFEStateOptionsSoundP8cUIState);
#ifdef SKIP_ASM
void cFEStateOptionsSound::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__20cFEStateOptionsSoundP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOptionsSound::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    if (message != 6) {
        if (message == 9) {
            return 0x100;
        }
    } else {
        return 0;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetPair__20cFEStateOptionsSoundP7cUIPairUi);
#ifdef SKIP_ASM
int cFEStateOptionsSound::onWidgetPair(cUIPair* pair, unsigned int message)
{
    return message ? 0x100 : 0;
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__20cFEStateOptionsSoundP8cUIThingUi);

INCLUDE_ASM("fe/festateoptions", updateWidget__20cFEStateOptionsSound);

INCLUDE_ASM("fe/festateoptions", func_0018BEF8);

INCLUDE_ASM("fe/festateoptions", __18cFEStateOptionsHUDP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOptionsHUD::cFEStateOptionsHUD(cUIEngine* engine) : cUIState(engine)
{
    setHashName(0x1E);
    D_004A14D8 = 0;
}
#endif

INCLUDE_ASM("fe/festateoptions", onCreateScreen__18cFEStateOptionsHUD);
#ifdef SKIP_ASM
void cFEStateOptionsHUD::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("21hud_opt"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    func_0018C478();
}
#endif

INCLUDE_ASM("fe/festateoptions", onGainFocus__18cFEStateOptionsHUDP8cUIState);
#ifdef SKIP_ASM
void cFEStateOptionsHUD::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festateoptions", onPopupEvent__18cFEStateOptionsHUDP8cUIStateUi);

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__18cFEStateOptionsHUDP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOptionsHUD::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    if (message != 6) {
        if (message == 9) {
            return 0x100;
        }
    } else {
        return 0;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__18cFEStateOptionsHUDP8cUIThingUi);

INCLUDE_ASM("fe/festateoptions", func_0018C478__18cFEStateOptionsHUD);

INCLUDE_ASM("fe/festateoptions", __25cFEStateOptionsControllerP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOptionsController::cFEStateOptionsController(cUIEngine* engine) : cUIState(engine)
{
    setHashName(0x1F);
    Unknown50 = 0;
    D_004A14DC = 0;
}
#endif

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

INCLUDE_ASM("fe/festateoptions", onDestroyScreen__25cFEStateOptionsController);
#ifdef SKIP_ASM
void cFEStateOptionsController::onDestroyScreen()
{
    func_0018D108(0, 0.0f, 0.0f);
    func_0018D108(1, 0.0f, 0.0f);
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/festateoptions", onPopupEvent__25cFEStateOptionsControllerP8cUIStateUi);

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__25cFEStateOptionsControllerP8cUIThingUi);

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__25cFEStateOptionsControllerP7cUIMenuUiUi);

INCLUDE_ASM("fe/festateoptions", onWidgetPair__25cFEStateOptionsControllerP7cUIPairUi);
#ifdef SKIP_ASM
int cFEStateOptionsController::onWidgetPair(cUIPair* pair, unsigned int message)
{
    return message ? 0x100 : 0;
}
#endif

INCLUDE_ASM("fe/festateoptions", func_0018CDC0__25cFEStateOptionsController);

INCLUDE_ASM("fe/festateoptions", func_0018CF50);

INCLUDE_ASM("fe/festateoptions", onUpdate__25cFEStateOptionsController);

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

INCLUDE_ASM("fe/festateoptions", __23cFEStateOptionsSaveLoadP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOptionsSaveLoad::cFEStateOptionsSaveLoad(cUIEngine* engine) : cUIState(engine)
{
    setHashName(0x20);
    mCurrentCtrl = 0;
}
#endif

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

INCLUDE_ASM("fe/festateoptions", onPreRender2D__23cFEStateOptionsSaveLoad);
#ifdef SKIP_ASM
void cFEStateOptionsSaveLoad::onPreRender2D()
{
    if (D_004A19D8) {
        cUIThing* widget = mpScreen->getObjectByHashName(GetHashValue32("3loadreplay"));
        if (widget) {
            DisableTextWidget(widget);
        }
        widget = mpScreen->getObjectByHashName(GetHashValue32("4new game"));
        if (widget) {
            DisableTextWidget(widget);
        }
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__23cFEStateOptionsSaveLoadP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOptionsSaveLoad::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festateoptions", onPopupEvent__23cFEStateOptionsSaveLoadP8cUIStateUi);

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__23cFEStateOptionsSaveLoadP8cUIThingUi);
#ifdef SKIP_ASM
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

INCLUDE_ASM("fe/festateoptions", __27cFEStateOptionsDeviceSelectP9cUIEngineibT3);
#ifdef SKIP_ASM
cFEStateOptionsDeviceSelect::cFEStateOptionsDeviceSelect(cUIEngine* engine, int type, bool isSaveScreen, bool online)
    : cFEMemCard(engine, type)
{
    mIsSaveScreen = isSaveScreen;
    mbOnline = online;
    mIsHidden = false;
    mbChoseToSave = false;
    setHashName(0x21);
    if (!isSaveScreen) {
        SSXApp->getMCManager()->PollForFullCard(false);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", cFEStateOptionsDeviceSelect_onCreateScreen);

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__27cFEStateOptionsDeviceSelectP7cUIMenuUiUi);

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__27cFEStateOptionsDeviceSelectP8cUIThingUi);

INCLUDE_ASM("fe/festateoptions", hideActionButtons__27cFEStateOptionsDeviceSelectb);

INCLUDE_ASM("fe/festateoptions", hideDeleteButton__27cFEStateOptionsDeviceSelectb);

INCLUDE_ASM("fe/festateoptions", hideMainButton__27cFEStateOptionsDeviceSelectbT1);

INCLUDE_ASM("fe/festateoptions", updateDone__27cFEStateOptionsDeviceSelect);

INCLUDE_ASM("fe/festateoptions", displayStatus__27cFEStateOptionsDeviceSelect);

