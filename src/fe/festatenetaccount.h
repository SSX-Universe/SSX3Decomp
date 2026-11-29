#ifndef FE_FESTATENETACCOUNT_H
#define FE_FESTATENETACCOUNT_H

#include "common.h"
#include "fe/festatenetbase.h"
#include "bx/bxstring.h"

class cUIMenu;
class cUIThing;
class cFEStateNetHelpPopup;

// The account screens of the festatenetaccount unit, named from their retail allocation tags (the July 17 prototype
// has a vtable named cFEStateSelectPersona; the PSP build has neither class). Only what decompiled code uses is
// declared.

// "cFEStateReadMessagePopup" (retail vtable 0x00467E18, constructor 0x001A77A0), 0x6FC bytes.
class cFEStateReadMessagePopup : public cFEStateNet {
public:
    cFEStateReadMessagePopup(cUIEngine* engine, cUIState* parentState, const char* name);

    /* 0x6D0 */ char Unknown6D0[0x2C];
};

// "cFEUseExistingAccount" (retail vtable 0x00469068, constructor 0x001AC010).
class cFEUseExistingAccount : public cFEStateNet {
public:
    cFEUseExistingAccount(cUIEngine* engine);
    virtual ~cFEUseExistingAccount();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual void func_001DE868(cUIState* popup);
    virtual int func_001A8E40(int event, void* data);

    // Unnamed (see docs/unnamed_symbols.md). The three checks show a popup and return false when a field is empty.
    bool func_001AC2B8();
    bool func_001AC360();
    bool func_001AC408();
    bool func_001AC448();
    void func_001AC9C0(cUIState* popup, unsigned int event);
    void func_001ACA88(cUIState* popup, unsigned int event);
    void func_001ACB48(cUIState* popup, unsigned int event);
    void func_001ACCD0(cUIState* popup, unsigned int event);
    void func_001ACDD0();

    /* 0x6D0 */ int Unknown6D0;
    /* 0x6D4 */ int Unknown6D4; // set while popup 0x82C is answered with 0x11
    /* 0x6D8 */ int Unknown6D8; // the request in flight (2, 3 or 4)
    /* 0x6DC */ cBXString Unknown6DC; // the e-mail address typed into popup 0x80F
    /* 0x6E0 */ cUIThing* mpTextForgotPassword;
};

// "cFEStateSelectPersona" (retail vtable 0x00468F50, constructor 0x001AD130), 0x6D8 bytes.
class cFEStateSelectPersona : public cFEStateNet {
public:
    cFEStateSelectPersona(cUIEngine* engine);
    virtual ~cFEStateSelectPersona();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void func_001DE868(cUIState* popup);
    virtual int func_001A8E40(int event, void* data);
    virtual void func_001AD9C8(cUIState* popup, unsigned int event); // slot 33

    // Unnamed (see docs/unnamed_symbols.md).
    void func_001AD208(const char* name);
    void func_001AD3E8(cUIMenu* menu);
    void func_001AD930(cUIState* popup, unsigned int event);
    void func_001ADC30(void* data);

    /* 0x6D0 */ int Unknown6D0; // set while a new persona's name is checked
    /* 0x6D4 */ int Unknown6D4; // the index of the persona to delete
};

#endif /* FE_FESTATENETACCOUNT_H */
