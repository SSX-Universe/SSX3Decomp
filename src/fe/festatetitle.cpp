#include "common.h"
#include "fe/ovstatepause.h"
#include "argb.h"
#include "fe/festatebackground.h"
#include "fe/festatetransition.h"
#include "ui/uistatestack.h"
#include "fe/festatetitle.h"
#include "fe/fereal.h"
#include "input/inputpad.h"
#include "input/input.h"
#include "main/ssxapp.h"
#include "bx/hashname.h"
#include "ui/uithing.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A17B8[] = "start";
#endif
// The frames left before the title menu takes focus (small data; real name unknown).
int gTitleScreenDelay = 300;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A17C8[] = "06title";
char D_004A17D0[] = "tReal";
#endif

INCLUDE_ASM("fe/festatetitle", DisableTextWidget__FP8cUIThing);
#ifdef SKIP_ASM
// Greys out a widget: it stops taking focus and is drawn at no more than half alpha.
void DisableTextWidget(cUIThing* pThing)
{
    pThing->setStatic(true);

    tARGB colour = pThing->mColour; // the PSP calls cUIThing::getColour
    if (colour.A > 0.5f) {
        colour.A = 0.5f;
        pThing->setColour(colour);
    }
}
#endif

INCLUDE_ASM("fe/festatetitle", onCreateScreen__18cFEStateBackground);
#ifdef SKIP_ASM
void cFEStateBackground::onCreateScreen()
{
    cUIScreen* screen = getEngine()->addScreenByHashName(this, GetHashValue32("snowanim"), 0);
    if (screen) {
        screen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festatetitle", onCreateScreen__18cFEStateTransition);
#ifdef SKIP_ASM
void cFEStateTransition::onCreateScreen()
{
    mpSnow = getEngine()->addScreenByHashName(this, GetHashValue32("transition"), 0);
    mpWhite = getEngine()->addScreenByHashName(this, GetHashValue32("whitefade"), 0);
}
#endif

INCLUDE_ASM("fe/festatetitle", onScreenEvent__18cFEStateTransitionP9cUIScreenUi);
#ifdef SKIP_ASM
// The screen's "end" event hides the state and the screen, and "start" shows them.
bool cFEStateTransition::onScreenEvent(cUIScreen* screen, unsigned int event)
{
    unsigned int end = GetHashValue32("end");
    unsigned int start = GetHashValue32("start");
    if (event == end) {
        mAttrState.mVisible = false;
        screen->mRootGroup.mAttr.mVisible = false;
    } else if (event == start) {
        mAttrState.mVisible = true;
        screen->mRootGroup.mAttr.mVisible = true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatetitle", handleEvent__18cFEStateTransitioniPv);
#ifdef SKIP_ASM
// Event 0 shows and plays the snow transition (with its sound), event 1 the white one.
int cFEStateTransition::handleEvent(int event, void* data)
{
    if (event == 0) {
        if (mpSnow) {
            mpSnow->mRootGroup.mAttr.mVisible = 1;
            mpSnow->playFrame(0, cUIThread::kTHREAD_PRIMARY);
            cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_SnowSwoosh);
        }
    } else if (event == 1) {
        if (mpWhite) {
            mpWhite->mRootGroup.mAttr.mVisible = 1;
            mpWhite->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatetitle", __13cFEStateTitleP9cUIEngine);
#ifdef SKIP_ASM
cFEStateTitle::cFEStateTitle(cUIEngine* pEngine) : cFEState(pEngine)
{
    mNumTicksIdle = 0;
    mHashName = 0;
}
#endif

INCLUDE_ASM("fe/festatetitle", onCreateScreen__13cFEStateTitle);
#ifdef SKIP_ASM
void cFEStateTitle::onCreateScreen()
{
    mNumTicksIdle = 0;
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("06title"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cAudioInterface::bxAudio()->SetFrontEndMusicState(0);
}
#endif

INCLUDE_ASM("fe/festatetitle", onGainTransition__13cFEStateTitleb);
#ifdef SKIP_ASM
bool cFEStateTitle::onGainTransition(bool bFirstTime)
{
    if (gTitleScreenDelay != 0) {
        gTitleScreenDelay--;
    }
    if (gTitleScreenDelay == 0) {
        cUIThing* menu = mpScreen->getObjectByHashName(GetHashValue32("Menu0000"));
        if (menu) {
            menu->setFocus(true);
        }
        cUIThing* text = mpScreen->getObjectByHashName(GetHashValue32("tReal"));
        if (text) {
            text->setVisible(true);
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatetitle", onUpdate__13cFEStateTitle);
#ifdef SKIP_ASM
// After 30 seconds without a button held, the attract movie plays.
void cFEStateTitle::onUpdate()
{
    cUIState::onUpdate();
    if (++mNumTicksIdle > 1800) {
        mNumTicksIdle = 0;
        cRealFE::playAttractMovie();
        return;
    }
    bool held = false;
    for (int i = 0; i < SSXApp->getNumInputs(); i++) {
        cInputPad* pad = SSXApp->getInput(i)->Pad;
        int numButtons = pad->getNumButtons();
        if (numButtons != 0) {
            for (int button = 0; button < numButtons; button++) {
                if (pad->isButtonHeld(button)) {
                    held = true;
                    break;
                }
            }
            if (held) {
                mNumTicksIdle = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatetitle", onPopupEvent__13cFEStateTitleP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateTitle::onPopupEvent(cUIState *, unsigned int)
{
}
#endif

INCLUDE_ASM("fe/festatetitle", onWidgetCreate__13cFEStateTitleP8cUIThing);
#ifdef SKIP_ASM
void cFEStateTitle::onWidgetCreate(cUIThing* pWidget)
{
    if (pWidget->getHashName() == GetHashValue32("tReal")) {
        pWidget->setMiscData(0);
        pWidget->setSound(cUIThing::kSOUNDERROR, 0);
    }
}
#endif

INCLUDE_ASM("fe/festatetitle", onWidgetEvent__13cFEStateTitleP8cUIThingUi);
#ifdef SKIP_ASM
// On accept, pushes whichever state the front end says follows the chosen item.
void cFEStateTitle::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (Event == cUIState::kONNEXT)
    {
        cUIState* next = getEngine()->mpCustomInterface->getNextState(this, pWidget->getMiscData());
        if (next != 0)
        {
            getEngine()->mStateStack.push(next);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatetitle", onWidgetMenu__13cFEStateTitleP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateTitle::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (event == cUIMenu::kONNEXT)
    {
        return cUIThing::kDODEFAULT;
    }
    return cUIThing::kDEFAULTFRAMEJUMP;
}
#endif

INCLUDE_RODATA("fe/festatetitle", D_0045FFD8);

INCLUDE_RODATA("fe/festatetitle", D_0045FFE8);

INCLUDE_RODATA("fe/festatetitle", D_0045FFF8);

INCLUDE_RODATA("fe/festatetitle", D_00460008);

INCLUDE_RODATA("fe/festatetitle", D_00460020);

