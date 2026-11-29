#ifndef FE_FESTATEBUYATTRIB_H
#define FE_FESTATEBUYATTRIB_H

#include "common.h"
#include "fe/festate.h"

class cUIScreen;
class cUIThing;

// The attribute-buying screen (PSP class and member names). Only what decompiled code uses is declared.
class cFEStateBuyAttrib : public cFEState {
public:
    void updateTotalCost();
    void updateBank();
    virtual void onWidgetCreate(cUIThing* widget);

    /* 0x48 */ cUIScreen* mpScreen;
    /* 0x4C */ char Unknown4C[0x54];
    /* 0xA0 */ int mTotalCost;
    /* 0xA4 */ int mBank;
    /* 0xA8 */ char UnknownA8[0x4];
    /* 0xAC */ cUIThing* mpAttribMenu; // the "AttribMenu" widget
};

#endif /* FE_FESTATEBUYATTRIB_H */
