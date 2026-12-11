#ifndef FE_FESTATEPROFILE_H
#define FE_FESTATEPROFILE_H

#pragma interface

#include "common.h"
#include "fe/fememcard.h"

// The profile load screen. displayStatus overrides cFEMemCard::displayStatus (vtable offset 0xD4), which
// isn't declared yet.
class cFEStateProfileLoad : public cFEMemCard {
public:
    cFEStateProfileLoad(); // the default constructor (never called)
    cFEStateProfileLoad(cUIEngine* engine, int screenAction, unsigned char ctrlBits);
    virtual ~cFEStateProfileLoad();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onRender2D();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);

    void updateDone();
    void displayStatus();
    void hideActionButtons(bool hide);
    void hideDeleteButton(bool hide);
    // One flag for the load screen, one for the others.
    void hideMainButton(bool hideOnLoad, bool hideOtherwise);
    void displayOn();
    void displayOff();
    void initGeneral();
    void initCreateScreen();
    void initLoadScreen();
    void initSaveScreen();
    void startSave();
    void setTypeOfQuit(int type) { mTypeOfQuit = type; } // unnamed

    static int mScreenAction; // 1 create, 2 load, 3 save

    /* 0x22C */ int miCntrlID;  // PSP 0x168: the first controller named in the control bits
    /* 0x230 */ bool mIsOn;     // PSP 0x16C
    /* 0x234 */ bool mIsHidden; // PSP 0x16D
    /* 0x238 */ unsigned short mTitle[32];
    /* 0x278 */ char Unknown278[0x4];
    /* 0x27C */ int mTypeOfQuit; // PSP 0x1B0
};


// Out-of-line copies in inline/festateprofile_1DE218 (#pragma implementation).

inline cFEStateProfileLoad::~cFEStateProfileLoad()
{
}

inline cFEStateProfileLoad::cFEStateProfileLoad() : cFEMemCard(0, 0)
{
}

#endif /* FE_FESTATEPROFILE_H */
