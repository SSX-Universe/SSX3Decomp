#ifndef FE_FESTATENETCONFIG_H
#define FE_FESTATENETCONFIG_H

#include "common.h"
#include "fe/festate.h"

class cUIText;

// The DNAS authentication screen (class name from the July 17 prototype). Only what decompiled code uses is
// declared.
class cFEStateAuthDNAS : public cFEState {
public:
    virtual void onWidgetCreate(cUIThing* widget);

    /* 0x048 */ char Unknown048[0x68C];
    /* 0x6D4 */ cUIText* mpTextAuth;
    /* 0x6D8 */ cUIThing* mpTextCancel;
    /* 0x6DC */ cUIThing* mpXButton;
    /* 0x6E0 */ cUIThing* mpSubmitRect;
};

#endif /* FE_FESTATENETCONFIG_H */
