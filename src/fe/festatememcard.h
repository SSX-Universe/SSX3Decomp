#ifndef FE_FESTATEMEMCARD_H
#define FE_FESTATEMEMCARD_H

#include "common.h"
#include "fe/fememcard.h"

// The state of vtable D_0046B570, a cFEMemCard. The class has no known symbols; the name is a placeholder.
class cFEStateMemCard : public cFEMemCard {
public:
    cFEStateMemCard(cUIEngine* engine); // allocated as "cFEStateMemCard" (cStartScreen::load)
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual bool onInputBegin(cUIInput* input);

    /* 0x22C */ char Unknown22C[0x1C]; // size 0x248 (cStartScreen::load allocates it)
};

#endif /* FE_FESTATEMEMCARD_H */
