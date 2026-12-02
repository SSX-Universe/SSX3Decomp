#ifndef FE_FESTATEMAINMENU_H
#define FE_FESTATEMAINMENU_H

#include "fe/festate.h"
#include "ui/uithing.h"

// The main menu state (a descriptive placeholder name; the PSP build has no symbols for it).
// Vtable at 0x0046B9E8.
class cFEStateMainMenu : public cFEState {
public:
    cFEStateMainMenu(cUIEngine* engine);
    virtual ~cFEStateMainMenu();
    virtual void onWidgetCreate(cUIThing* widget);

    /* 0x48 */ char Unknown48[0x10]; // size 0x58 (the allocation)
};

#endif /* FE_FESTATEMAINMENU_H */
