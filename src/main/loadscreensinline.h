#ifndef MAIN_LOADSCREENSINLINE_H
#define MAIN_LOADSCREENSINLINE_H

#include "main/loadscreens.h"

// The main/loadscreens.h inlines whose bodies have string literals (out-of-line copies in inline/loadscreens_245228).
// Kept out of that header: EE GCC 2.95 writes the string literals of every inline body it parses into the unit's
// .rodata, so every unit including it would get copies retail doesn't have. The real build (which links every
// function from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
#include "be/be.h"
#include "be/beintplayer.h"
#include "fe/festatememcard.h"
#include "render/graphicsman.h"
#include "bx/memman.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "bx/appman.h"
#include "util/bxustr.h"
#include <stdio.h>

inline cGameLoadStateOutLodge::~cGameLoadStateOutLodge() {}

inline void cGameLoadStateOutLodge::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("118loadoutlodge"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}

inline void cGameLoadStateOutLodge::onWidgetCreate(cUIThing* widget) {}

// Shows the load progress as a percentage.
inline bool cGameLoadStateOutLodge::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    return false;
}

inline cGameLoadStateConquer::~cGameLoadStateConquer() {}

// Shows the controller layout of the first player's mapping (0 is the default, otherwise pro).
inline void cGameLoadStateConquer::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("110ctrl_load"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    const char* defaultCtrl = "CtrlPS2_default";
    const char* proCtrl = "CtrlPS2_pro";
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int mapping = players->getControllerMapping(0);
    cUIThing* thing;
    thing = mpScreen->getObjectByHashName(GetHashValue32(defaultCtrl));
    if (thing) {
        thing->setVisible(mapping == 0);
    }
    thing = mpScreen->getObjectByHashName(GetHashValue32("default text"));
    if (thing) {
        thing->setVisible(mapping == 0);
    }
    thing = mpScreen->getObjectByHashName(GetHashValue32(proCtrl));
    if (thing) {
        thing->setVisible(mapping != 0);
    }
    thing = mpScreen->getObjectByHashName(GetHashValue32("pro text"));
    if (thing) {
        thing->setVisible(mapping != 0);
    }
}

inline void cGameLoadStateConquer::onWidgetCreate(cUIThing* widget) {}

// Shows the load progress as a percentage.
inline bool cGameLoadStateConquer::onGainTransition(bool firstTime)
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("%")));
    if (text) {
        unsigned short percent[0x68];
        sprintf(percent, "%3d%%", (int)cAppMan::getAppMan()->getLoadTimer()->loadpercent);
        text->setUnicodeString(percent);
    }
    return false;
}

// Says which mode is on, with only a "continue" answer; progressive scan has 300 frames to be confirmed.
inline void cFEStateProgressiveVerifyPS2::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("supopup"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Title")));
    if (title) {
        if (!mInterlaced) {
            title->setAsciiString("The display mode has been switched to Progressive Mode.");
        } else {
            title->setAsciiString("The display mode has been set to interlaced mode.");
        }
    }
    cUIText* yes = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("yes")));
    if (yes) {
        yes->setUnicodeStringByID(GetHashValue32("kT_CMNContinue"));
    }
    cUIThing* no = mpScreen->getObjectByHashName(GetHashValue32("no"));
    if (no) {
        no->setVisible(false);
        no->setStatic(true);
    }
    mTimer = 300;
}

// When the time runs out on progressive scan, goes back to interlaced.
inline void cFEStateProgressiveVerifyPS2::onUpdate()
{
    if (mTimer != 0 && --mTimer == 0 && !mInterlaced) {
        mInterlaced = true;
        cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Title")));
        if (title) {
            if (!mInterlaced) {
                title->setAsciiString("The display mode has been switched to Progressive Mode.");
            } else {
                title->setAsciiString("The display mode has been set to interlaced mode.");
            }
        }
        cUIText* yes = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("yes")));
        if (yes) {
            yes->setUnicodeStringByID(GetHashValue32("kT_CMNContinue"));
        }
        cUIThing* no = mpScreen->getObjectByHashName(GetHashValue32("no"));
        if (no) {
            no->setVisible(false);
            no->setStatic(true);
        }
        GrMan->SetDTV(false);
    }
    cUIState::onUpdate();
}

// "Continue" goes on to the memory card check.
inline void cFEStateProgressiveVerifyPS2::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget && event == cUIState::kONNEXT && widget->getHashName() == GetHashValue32("yes")) {
        cUIState* state = new ("cFEStateMemCard", 0, 0) cFEStateMemCard(getEngine());
        getEngine()->getStateStack()->push(state);
    }
}

inline int cFEStateProgressiveVerifyPS2::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    return event == cUIMenu::kONNEXT ? 0x101 : 0;
}

inline void cFEStateProgressive::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("supopup"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Title")));
    if (title) {
        title->setAsciiString("Do you want to display the game in Progressive Mode?");
    }
}

// "yes" switches to progressive scan; either answer opens the confirmation.
inline void cFEStateProgressive::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget && event == cUIState::kONNEXT) {
        if (widget->getHashName() == GetHashValue32("yes")) {
            cUIState* verify = new ("cFEStateProgressiveVerifyPS2", 0, 0) cFEStateProgressiveVerifyPS2(getEngine(), false);
            getEngine()->getStateStack()->push(verify);
            GrMan->SetDTV(true);
        } else {
            cUIState* verify = new ("cFEStateProgressiveVerifyPS2", 0, 0) cFEStateProgressiveVerifyPS2(getEngine(), true);
            getEngine()->getStateStack()->push(verify);
        }
    }
}
#endif

#endif
