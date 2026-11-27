#ifndef FE_FESTATEPROFILE_H
#define FE_FESTATEPROFILE_H

#include "common.h"
#include "fe/fememcard.h"

// The profile load screen. displayStatus overrides cFEMemCard::displayStatus (vtable offset 0xD4), which
// isn't declared yet.
class cFEStateProfileLoad : public cFEMemCard {
public:
    virtual ~cFEStateProfileLoad();
    virtual void onDestroyScreen();
    virtual void onRender2D();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);

    void displayStatus();
    void hideDeleteButton(bool hide);
    void displayOn();
    void displayOff();
};

#endif /* FE_FESTATEPROFILE_H */
