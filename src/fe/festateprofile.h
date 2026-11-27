#ifndef FE_FESTATEPROFILE_H
#define FE_FESTATEPROFILE_H

#include "common.h"
#include "fe/fememcard.h"

// The profile load screen. displayStatus overrides cFEMemCard::displayStatus (vtable offset 0xD4), which
// isn't declared yet.
class cFEStateProfileLoad : public cFEMemCard {
public:
    virtual ~cFEStateProfileLoad();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onRender2D();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);

    void displayStatus();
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

    static int mScreenAction; // 1 create, 2 load, 3 save
};

#endif /* FE_FESTATEPROFILE_H */
