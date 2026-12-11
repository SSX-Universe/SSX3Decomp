#include "common.h"
#include "fe/festateeventselect.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "fe/fecustom.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"
#include "ui/uimenu.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A14B0[] = "Map";
#endif

INCLUDE_ASM("fe/festateeventselect", __19cFEStateEventSelectP9cUIEnginec);
#ifdef SKIP_ASM
cFEStateEventSelect::cFEStateEventSelect(cUIEngine* engine, char flag) : cFEState(engine)
{
    mHashName = 19;
    mMap.init();
}
#endif

INCLUDE_ASM("fe/festateeventselect", onCreateScreen__19cFEStateEventSelect);
#ifdef SKIP_ASM
void cFEStateEventSelect::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("Map"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIScreen* screen = getEngine()->addScreenByHashName(this, GetHashValue32("femap_template"), 0);
    if (screen) {
        screen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUITemplate_MAP::mMapStyle = kMAPSTYLE_FE_SELECTPEAKEVENT;
    mMap.onCreateScreen(mpScreen, this);
}
#endif

INCLUDE_ASM("fe/festateeventselect", onWidgetCreate__19cFEStateEventSelectP8cUIThing);
#ifdef SKIP_ASM
void cFEStateEventSelect::onWidgetCreate(cUIThing* widget)
{
    mMap.onWidgetCreate(widget);
}
#endif

INCLUDE_ASM("fe/festateeventselect", onGainTransition__19cFEStateEventSelectb);
#ifdef SKIP_ASM
bool cFEStateEventSelect::onGainTransition(bool gained)
{
    return mMap.onGainTransition(gained);
}
#endif

INCLUDE_ASM("fe/festateeventselect", onGainFocus__19cFEStateEventSelectP8cUIState);
#ifdef SKIP_ASM
void cFEStateEventSelect::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
    mMap.onGainFocus();
}
#endif

INCLUDE_ASM("fe/festateeventselect", onDestroyScreen__19cFEStateEventSelect);
#ifdef SKIP_ASM
void cFEStateEventSelect::onDestroyScreen()
{
    cUIState::onDestroyScreen();
    mMap.onDestroyScreen();
}
#endif

extern int gFEPath; // 1 on the online path (see docs/unnamed_symbols.md)

INCLUDE_ASM("fe/festateeventselect", onWidgetEvent__19cFEStateEventSelectP8cUIThingUi);
#ifdef SKIP_ASM
// Accepting or cancelling once the map is done with it: online, the screen plays out and pops; otherwise the
// next (or previous) state is pushed behind the transition.
void cFEStateEventSelect::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (event == cUIState::kONNEXT) {
        if (1 != mMap.onWidgetEvent(widget, cUIState::kONNEXT)) {
            return;
        }
        bool online = gFEPath == 1;
        if (online) {
            unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            getEngine()->getStateStack()->pop(1);
        } else {
            cUIState* state = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
            if (state) {
                cUIState* transition = static_cast<cFECustom*>(getEngine()->getCustomInterface())->mpTransition;
                if (transition) {
                    transition->handleEvent(1, 0);
                }
                unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
                getEngine()->getStateStack()->push(state);
            }
        }
    } else if (event == cUIState::kONPREV) {
        if (1 != mMap.onWidgetEvent(widget, cUIState::kONPREV)) {
            return;
        }
        bool online = gFEPath == 1;
        if (online) {
            unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            getEngine()->getStateStack()->pop(1);
        } else {
            cUIState* state = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
            if (state) {
                cUIState* transition = static_cast<cFECustom*>(getEngine()->getCustomInterface())->mpTransition;
                if (transition) {
                    transition->handleEvent(1, 0);
                }
                unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
                getEngine()->getStateStack()->push(state);
            }
        }
    } else {
        mMap.onWidgetEvent(widget, event);
    }
}
#endif

INCLUDE_ASM("fe/festateeventselect", onWidgetMenu__19cFEStateEventSelectP7cUIMenuUiUi);
#ifdef SKIP_ASM
// 0x101 when the map template handled the menu event, 0 otherwise.
int cFEStateEventSelect::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value)
{
    if (!mMap.onWidgetMenu(menu, event, value)) {
        return cUIThing::kDONOTHING;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festateeventselect", onInputBegin__19cFEStateEventSelectP8cUIInput);
#ifdef SKIP_ASM
// Hands the input to the world map template embedded in the state.
bool cFEStateEventSelect::onInputBegin(cUIInput* input)
{
    return mMap.onInputBegin(input);
}
#endif

INCLUDE_ASM("fe/festateeventselect", onInputAlways__19cFEStateEventSelectP8cUIInput);
#ifdef SKIP_ASM
void cFEStateEventSelect::onInputAlways(cUIInput* input)
{
    mMap.onInputAlways(input);
    cUIState::onInputAlways(input);
}
#endif

INCLUDE_ASM("fe/festateeventselect", onUpdate__19cFEStateEventSelect);
#ifdef SKIP_ASM
void cFEStateEventSelect::onUpdate()
{
    cUIState::onUpdate();
    mMap.onUpdate();
}
#endif

INCLUDE_RODATA("fe/festateeventselect", D_0045DC50);

INCLUDE_RODATA("fe/festateeventselect", D_0045DC60);

