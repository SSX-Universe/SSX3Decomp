#ifndef FE_FESTATEMAINMENU_H
#define FE_FESTATEMAINMENU_H

#include "fe/festate.h"
#include "ui/uithing.h"

// The main menu state (a descriptive placeholder name; the PSP build has no symbols for it).
// Vtable at 0x0046B9E8.
class cFEStateMainMenu : public cFEState {
public:
    virtual void onWidgetCreate(cUIThing* widget);
};

#endif /* FE_FESTATEMAINMENU_H */
