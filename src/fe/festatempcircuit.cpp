#include "common.h"
#include "fe/festatempcircuit.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"
#include "ui/uilistbox.h"
#include "ui/uistatestack.h"
#include "be/be.h"
#include "be/beintplayer.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A19E8[] = "ListBox";
#endif

INCLUDE_ASM("fe/festatempcircuit", __17cFEStateMPCircuitP9cUIEngine);
#ifdef SKIP_ASM
cFEStateMPCircuit::cFEStateMPCircuit(cUIEngine* engine) : cFEState(engine)
{
    mHashName = 0x17;
}
#endif

INCLUDE_ASM("fe/festatempcircuit", onCreateScreen__17cFEStateMPCircuit);
#ifdef SKIP_ASM
void cFEStateMPCircuit::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("108cct_select"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIThing* list = mpScreen->getObjectByHashName(GetHashValue32("ListBox"));
    if (list != 0) {
        list->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
        list->setWrap(true);
        fillListBox(list);
    }
}
#endif

INCLUDE_ASM("fe/festatempcircuit", onWidgetCreate__17cFEStateMPCircuitP8cUIThing);
#ifdef SKIP_ASM
void cFEStateMPCircuit::onWidgetCreate(cUIThing*) {}
#endif

INCLUDE_ASM("fe/festatempcircuit", onGainFocus__17cFEStateMPCircuitP8cUIState);
#ifdef SKIP_ASM
// Plays the frame named after the circuit the list box shows.
void cFEStateMPCircuit::onGainFocus(cUIState* state)
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("ListBox")));
    if (list) {
        unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32(list->getCurrentAsciiText()));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
    }
    updateWidget();
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festatempcircuit", onWidgetEvent__17cFEStateMPCircuitP8cUIThingUi);
#ifdef SKIP_ASM
// Event 9 comes from the circuit list box: play the frame named after the picked circuit.
void cFEStateMPCircuit::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT: {
        cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
        if (next != 0) {
            getEngine()->getStateStack()->push(next);
        }
        break;
    }
    case cUIState::kONPREV: {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    case cUIState::kONCHANGE: {
        unsigned int frame = mpScreen->getFrameByLabel(
            GetHashValue32(static_cast<cUIListBox*>(widget)->getCurrentAsciiText()));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        updateWidget();
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatempcircuit", fillListBox__17cFEStateMPCircuitP8cUIThing);
#ifdef SKIP_ASM
void cFEStateMPCircuit::fillListBox(cUIThing*) {}
#endif

INCLUDE_ASM("fe/festatempcircuit", updateWidget__17cFEStateMPCircuit);
#ifdef SKIP_ASM
void cFEStateMPCircuit::updateWidget()
{
}
#endif

INCLUDE_ASM("fe/festatempcircuit", func_001A34B0);
#ifdef SKIP_ASM
extern "C" int func_001A34B0()
{
    return -1;
}
#endif

// The most locked peaks (of peaks 1 and 2) either human rider has (unnamed; no callers in code, no PSP counterpart).
INCLUDE_ASM("fe/festatempcircuit", getTopUnlockedPeakNum__Fv);
#ifdef SKIP_ASM
unsigned char getTopUnlockedPeakNum()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    unsigned char most = 0;
    for (char player = 0; player < 2; player++) {
        int rider = players->getHumanRider(player != 0);
        unsigned char locked = 0;
        for (char peak = 1; peak < 3; peak++) {
            locked += players->isPeakLocked(rider, static_cast<eBEPeakID>(peak));
        }
        if (most < locked) {
            most = locked;
        }
    }
    return most;
}
#endif

INCLUDE_RODATA("fe/festatempcircuit", D_004613C8);

INCLUDE_RODATA("fe/festatempcircuit", D_004613D8);

INCLUDE_RODATA("fe/festatempcircuit", D_004613E8);

INCLUDE_RODATA("fe/festatempcircuit", D_004613F8);

