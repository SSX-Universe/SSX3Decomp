#include "common.h"
#include "ui/uistate.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "bx/hashname.h"

INCLUDE_ASM("ui/uistate", __8cUIStateP9cUIEngine);
#ifdef SKIP_ASM
cUIState::cUIState(cUIEngine* pEngine)
    : mHashName(0), mpEngine(pEngine), mCurrentCtrl(-1), mCtrlBits(0xF), mpParentState(0)
{
    mpScreen = 0;
    mUserNum = -1;
}
#endif

INCLUDE_ASM("ui/uistate", __8cUIStateP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cUIState::cUIState(cUIEngine* pEngine, cUIState* pParentState)
    : mHashName(0), mpEngine(pEngine), mCurrentCtrl(-1), mCtrlBits(0xF), mpParentState(pParentState)
{
    mpScreen = 0;
    mUserNum = -1;
}
#endif

INCLUDE_ASM("ui/uistate", _$_8cUIState);
#ifdef SKIP_ASM
cUIState::~cUIState()
{
    mScreens.destroyList();
}
#endif

INCLUDE_ASM("ui/uistate", setCtrlBitsByCtrlIndex__8cUIStatec);
#ifdef SKIP_ASM
void cUIState::setCtrlBitsByCtrlIndex(char ctrl)
{
    if (ctrl < 0) {
        mCtrlBits = 0xFF;
        return;
    }
    char bit = 1 << ctrl;
    mCtrlBits |= bit;
}
#endif

INCLUDE_ASM("ui/uistate", clearCtrlBits__8cUIStatec);
#ifdef SKIP_ASM
void cUIState::clearCtrlBits(char ctrl)
{
    char mask = ~(1 << ctrl);
    mCtrlBits &= mask;
}
#endif

INCLUDE_ASM("ui/uistate", onDestroyScreen__8cUIState);
#ifdef SKIP_ASM
void cUIState::onDestroyScreen()
{
    mScreens.destroyList();
}
#endif

INCLUDE_ASM("ui/uistate", onGainFocus__8cUIStateP8cUIState);
#ifdef SKIP_ASM
void cUIState::onGainFocus(cUIState*)
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        onMenuGainFocus(&screen->mRootGroup);
    }
}
#endif

INCLUDE_ASM("ui/uistate", onInputAlways__8cUIStateP8cUIInput);
#ifdef SKIP_ASM
void cUIState::onInputAlways(cUIInput *) {}
#endif

INCLUDE_ASM("ui/uistate", onUpdate__8cUIState);
#ifdef SKIP_ASM
// Polls both pads (mCtrlBits says which ones may press a key). The first pad with input goes to
// onInputBegin, then to the focused screens until one takes it, and finally to onInputAlways.
void cUIState::onUpdate()
{
    cUIInput* input = getEngine()->mpInput;
    char mask = mCtrlBits;
    for (mCurrentCtrl = 0; mCurrentCtrl < 2; mCurrentCtrl++) {
        input->setPadNum(mCurrentCtrl);
        if (input->isActive() && (input->getKeyReady() || (input->keyPressed() && (mask & 1)))) {
            if (!onInputBegin(input)) {
                cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
                if (screen) {
                    do {
                        if (screen->hasFocus() && screen->onInput(input)) {
                            break;
                        }
                        screen = static_cast<cUIScreen*>(screen->next());
                    } while (!screen->isSentinel());
                }
            }
            onInputAlways(input);
            break;
        }
        mask >>= 1;
    }
    mCurrentCtrl = -1;
}
#endif

INCLUDE_ASM("ui/uistate", onMenuGainFocus__8cUIStateP8cUIGroup);
#ifdef SKIP_ASM
void cUIState::onMenuGainFocus(cUIGroup* pRootGroup)
{
    pRootGroup->setFocus(true);
}
#endif

INCLUDE_ASM("ui/uistate", onRender2D__8cUIState);
#ifdef SKIP_ASM
void cUIState::onRender2D()
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        onPreRender2D();
        do {
            cUIThing* root = &screen->mRootGroup;
            if (root->isVisible()) {
                root->render2D(0.0f, 0.0f);
            }
            screen = static_cast<cUIScreen*>(screen->next());
        } while (!screen->isSentinel());
    }
}
#endif

INCLUDE_ASM("ui/uistate", addScreen__8cUIStateP9cUIScreen);
#ifdef SKIP_ASM
void cUIState::addScreen(cUIScreen* pScreen)
{
    mScreens.addToEnd(pScreen);
}
#endif

INCLUDE_ASM("ui/uistate", hideScreens__8cUIState);
#ifdef SKIP_ASM
void cUIState::hideScreens()
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        do {
            cUIThing* root = &screen->mRootGroup;
            if (root->isVisible()) {
                root->setVisible(false);
            }
            screen = static_cast<cUIScreen*>(screen->next());
        } while (!screen->isSentinel());
    }
}
#endif

INCLUDE_ASM("ui/uistate", showScreens__8cUIState);
#ifdef SKIP_ASM
void cUIState::showScreens()
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        do {
            cUIThing* root = &screen->mRootGroup;
            if (root->isVisible()) {
                root->setVisible(true);
            }
            screen = static_cast<cUIScreen*>(screen->next());
        } while (!screen->isSentinel());
    }
}
#endif

INCLUDE_ASM("ui/uistate", updateScreens__8cUIState);
#ifdef SKIP_ASM
void cUIState::updateScreens()
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        do {
            screen->update();
            screen = static_cast<cUIScreen*>(screen->next());
        } while (!screen->isSentinel());
    }
}
#endif

INCLUDE_ASM("ui/uistate", hideObjSafe__8cUIStatePc);
#ifdef SKIP_ASM
void cUIState::hideObjSafe(char* objName)
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        do {
            cUIThing* thing = screen->getObjectByHashName(GetHashValue32(objName));
            if (thing != 0) {
                thing->setVisible(false);
                return;
            }
            screen = static_cast<cUIScreen*>(screen->next());
        } while (!screen->isSentinel());
    }
}
#endif

INCLUDE_ASM("ui/uistate", showObjSafe__8cUIStatePc);
#ifdef SKIP_ASM
void cUIState::showObjSafe(char* objName)
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        do {
            cUIThing* thing = screen->getObjectByHashName(GetHashValue32(objName));
            if (thing != 0) {
                thing->setVisible(true);
                return;
            }
            screen = static_cast<cUIScreen*>(screen->next());
        } while (!screen->isSentinel());
    }
}
#endif
