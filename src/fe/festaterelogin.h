#ifndef FE_FESTATERELOGIN_H
#define FE_FESTATERELOGIN_H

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
    virtual int func_001A8E40(int event, void* data);
    virtual void func_001BF378(cUIState* popup, unsigned int event);
};

#endif /* FE_FESTATERELOGIN_H */
