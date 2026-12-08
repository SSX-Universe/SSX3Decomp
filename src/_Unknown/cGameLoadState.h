#ifndef _UNKNOWN_CGAMELOADSTATE_H
#define _UNKNOWN_CGAMELOADSTATE_H

#include "common.h"
#include "ui/uistate.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "main/ssxapp.h"
#include "fe/felocale.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "util/bxustr.h"
#include <string.h>

#pragma interface

// The quick-play event load screen. Only what decompiled code uses is declared (its base class isn't confirmed).
class cGameLoadScreen;

class cGameLoadState : public cUIState {
public:
    cGameLoadState(cUIEngine* engine) : cUIState(engine) { mpParentModule = 0; } // allocated by cGameLoadScreen::load
    virtual ~cGameLoadState();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    // A multiplayer match fills the 102MPMatch screen, the others 99QPEvent. Declared before the widget
    // functions, so their bodies aren't inlined into it.
    virtual void onWidgetCreate(cUIThing* widget)
    {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        bool multiplayer = race->getGamePath() == kGAMEPATH_MULTIPLAYER;

        if (!multiplayer) {
            widgetCreateQP(widget);
        } else {
            widgetCreateMultiP(widget);
        }
    }
    // July 17 names (inline; emitted in reverse order of declaration).
    void updateWidget(char userNum); // sets up a player's part of the screen (called for 0 and 1)
    void widgetCreateQP(cUIThing* widget);
    void widgetCreateMultiP(cUIThing* widget);

    /* 0x48 */ cGameLoadScreen* mpParentModule; // size 0x4C
};

// Its string literals would put a copy of them into .rodata of every file that includes this header, so the
// real build (which links every function from asm) only gets the declaration (docs/data_sections.md).
#ifdef SKIP_ASM
// The event's location text ("<peak name>-<location name>"), or shows the title of the event's game mode.
inline void cGameLoadState::widgetCreateMultiP(cUIThing* widget)
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));

    if (widget->getHashName() == GetHashValue32("Location Text")) {
        unsigned short text[100];
        memset(text, 0, sizeof(text));
        const char* format = "%s-%S";
        switch (newRace->getLocationPeak()) {
        case 0:
            sprintf(text, format, SSXApp->getFELocale()->getString("kT_Peak1name"), newRace->getLocationName());
            break;
        case 1:
            sprintf(text, format, SSXApp->getFELocale()->getString("kT_Peak2name"), newRace->getLocationName());
            break;
        case 2:
            sprintf(text, format, SSXApp->getFELocale()->getString("kT_Peak3name"), newRace->getLocationName());
            break;
        }
        static_cast<cUIText*>(widget)->setUnicodeString(text);
        return;
    }

    switch (newRace->getGameMode()) {
    case 0:
        if (widget->getHashName() == GetHashValue32("Title Multi Race")) {
            widget->setVisible(true);
        }
        break;
    case 1:
        if (widget->getHashName() == GetHashValue32("Title Multi SS")) {
            widget->setVisible(true);
        }
        break;
    case 2:
        if (widget->getHashName() == GetHashValue32("Title Multi BA")) {
            widget->setVisible(true);
        }
        break;
    case 3:
        if (widget->getHashName() == GetHashValue32("Title Multi SP")) {
            widget->setVisible(true);
        }
        break;
    case 4:
        if (widget->getHashName() == GetHashValue32("Title Multi Race")) {
            widget->setVisible(true);
        }
        break;
    case 5:
        if (widget->getHashName() == GetHashValue32("Title Multi BC")) {
            widget->setVisible(true);
        }
        break;
    case 6:
        if (widget->getHashName() == GetHashValue32("Title Multi BC")) {
            widget->setVisible(true);
        }
        break;
    }
}
#endif

#endif /* _UNKNOWN_CGAMELOADSTATE_H */
