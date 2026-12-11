#ifndef FE_FESTATERELOGIN_H
#define FE_FESTATERELOGIN_H

#pragma interface

#include "common.h"
#include "fe/festatenetcreate.h"

// "cFEStateRelogin", 0x6D4 bytes (retail vtable 0x00468050): the login screen the front end starts on after an online
// race (cRealFE::loadStartState). Named from its allocation tag and the July 17 vtable. Only what decompiled code uses
// is declared.
class cFEStateRelogin : public cFEStateLogin {
public:
    cFEStateRelogin();
    cFEStateRelogin(cUIEngine* engine);
    virtual ~cFEStateRelogin();
    virtual bool onLoseTransition();
    void onCreateScreen();
    void onWidgetCreate(cUIThing* widget);
    void onPopupEvent(cUIState* popup, unsigned int event);
    virtual int onNetEvent(int event, void* data); // descriptive name
    virtual void onNetConfigPopupEvent(cUIState* popup, unsigned int event);
};


// Out-of-line copies in inline/festatenetmainmenu_1E0E98 (#pragma implementation).

inline cFEStateRelogin::cFEStateRelogin() : cFEStateLogin(0) {}

inline cFEStateRelogin::~cFEStateRelogin()
{
}

inline bool cFEStateRelogin::onLoseTransition()
{
    return true;
}

#endif /* FE_FESTATERELOGIN_H */
