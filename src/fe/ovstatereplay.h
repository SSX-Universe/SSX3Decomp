#ifndef FE_OVSTATEREPLAY_H
#define FE_OVSTATEREPLAY_H

#pragma interface

#include "common.h"
#include "fe/fememcard.h"

// Saving the replay after an event, and the save options screen. Both are memory card screens; the slot numbers
// are cFEMemCard's.
class cOVState_SAVEREPLAY : public cFEMemCard {
public:
    cOVState_SAVEREPLAY(); // the default constructor (never called)
    cOVState_SAVEREPLAY(cUIEngine* engine, tOVStateEnum state);
    virtual ~cOVState_SAVEREPLAY();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
    virtual void displayStatus(); // slot 26
    virtual void updateDone(); // slot 33
    virtual void hideActionButtons(bool hide); // slot 37
    virtual void hideDeleteButton(bool hide); // slot 38
    virtual void hideMainButton(bool hide, bool other); // slot 39

    /* 0x22C */ bool mIsHidden; // the action button prompts are hidden
    /* 0x230 */ unsigned short mTitle[32]; // scratch for each slot's title
    /* 0x270 */ char Unknown270[4]; // retail allocates 0x274 bytes (cOVStateManager::triggerOverlay)
};

class cOVState_SAVEOPTIONS : public cFEMemCard {
public:
    cOVState_SAVEOPTIONS(); // the default constructor (never called)
    cOVState_SAVEOPTIONS(cUIEngine* engine, tOVStateEnum state);
    virtual ~cOVState_SAVEOPTIONS();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onWidgetEvent(cUIThing* thing, unsigned int event);
    virtual void displayStatus(); // slot 26
    virtual void updateDone(); // slot 33
    virtual void hideActionButtons(bool hide); // slot 37
    virtual void hideDeleteButton(bool hide); // slot 38
    virtual void hideMainButton(bool hide, bool other); // slot 39

    /* 0x22C */ bool mIsHidden;
    /* 0x230 */ unsigned short mTitle[32]; // the save slot's title
    /* 0x270 */ char Unknown270[4]; // retail allocates 0x274 bytes (cOVStateManager::triggerOverlay)
};


// Out-of-line copies in inline/ovstatereplay_222030 (#pragma implementation).

inline cOVState_SAVEREPLAY::~cOVState_SAVEREPLAY()
{
}

inline cOVState_SAVEREPLAY::cOVState_SAVEREPLAY() : cFEMemCard(0, 0)
{
}

inline cOVState_SAVEOPTIONS::~cOVState_SAVEOPTIONS()
{
}

inline cOVState_SAVEOPTIONS::cOVState_SAVEOPTIONS() : cFEMemCard(0, 0)
{
}

#endif /* FE_OVSTATEREPLAY_H */
