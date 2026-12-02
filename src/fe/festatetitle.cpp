#include "common.h"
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

INCLUDE_ASM("fe/festatetitle", __13cFEStateTitleP9cUIEngine);
#ifdef SKIP_ASM
cFEStateTitle::cFEStateTitle(cUIEngine* engine) : cFEState(engine)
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
    cAudioInterface::bxAudio()->func_0028F140(0);
}
#endif

INCLUDE_ASM("fe/festatetitle", onGainTransition__13cFEStateTitleb);
#ifdef SKIP_ASM
// The frames left before the title menu takes focus (small data; real name unknown).
extern int D_004A17C0;

bool cFEStateTitle::onGainTransition(bool gained)
{
    if (D_004A17C0 != 0) {
        D_004A17C0--;
    }
    if (D_004A17C0 == 0) {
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
void cFEStateTitle::onWidgetCreate(cUIThing* thing)
{
    if (thing->getHashName() == GetHashValue32("tReal")) {
        thing->setMiscData(0);
        thing->setSound(0, 0);
    }
}
#endif

INCLUDE_ASM("fe/festatetitle", onWidgetEvent__13cFEStateTitleP8cUIThingUi);
#ifdef SKIP_ASM
// On accept, pushes whichever state the front end says follows the chosen item.
void cFEStateTitle::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (event == 5)
    {
        cUIState* next = getEngine()->mpCustomInterface->getNextState(this, thing->getMiscData());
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
    if (event == 6)
    {
        return 0x101;
    }
    return 0x100;
}
#endif

