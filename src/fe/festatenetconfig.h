#ifndef FE_FESTATENETCONFIG_H
#define FE_FESTATENETCONFIG_H

#include "common.h"
#include "fe/festatenetbase.h"

class cUIText;
class cUIInput;
class cUIMenu;
class cUIListBox;
class cUIScreen;
class cBEInterface;

// The online screens' class names come from the memory tags their allocations pass (cFEStateAuthDNAS from
// the July 17 prototype). Only what decompiled code uses is declared.

// The challenge-received popup (retail vtable 0x00468D20, size 0x6D8).
class cFEStateChallengeReceivedPopup : public cUnknownFEStateNet {
public:
    cFEStateChallengeReceivedPopup(cUIEngine* engine, cUIState* parentState, const char* name);
    virtual bool onGainTransition(bool gain);
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual void updateSkip();
    // Slot 33, new in this class.
    virtual void func_001B0628(cUIState* state, unsigned int event);
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001B0850(cBEInterface* playerInterface, cUIScreen* screen);

    /* 0x6D0 */ cBXString mName;
    /* 0x6D4 */ int Unknown6D4;
};

// The online character select screen (retail vtable 0x00468C10, size 0x6E4).
class cFEStateOnlineCharacterSelect : public cUnknownFEStateNet {
public:
    cFEStateOnlineCharacterSelect(cUIEngine* engine);
    virtual void onUpdate();
    virtual bool onInputBegin(cUIInput* input);
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001B1F18(cUIState* state, unsigned int event);

    /* 0x6D0 */ char Unknown6D0[0x8];
    /* 0x6D8 */ int Unknown6D8;
    /* 0x6DC */ int Unknown6DC;
    /* 0x6E0 */ char Unknown6E0[0x4];
};

// The online chat room (retail vtable 0x0046AE58, size 0x73C).
class cFEStateChatRoom : public cUnknownFEStateNet {
public:
    cFEStateChatRoom(cUIEngine* engine); // allocation tag "cFEStateChatRoom"
    virtual ~cFEStateChatRoom();
    virtual void onMenuGainFocus(cUIGroup* group);
    virtual void onGainFocus(cUIState* state);
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual void updateSkip();
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001B2378(int arg);
    void func_001B35B0(cUIState* state, unsigned int event);
    void func_001B3760(cUIState* state, unsigned int event);
    void func_001B37D8(cUIState* state, unsigned int event);
    void func_001B3BF0();

    /* 0x6D0 */ char Unknown6D0[0x2C];
    /* 0x6FC */ cUIMenu* Unknown6FC;
    /* 0x700 */ cUIMenu* Unknown700;
    /* 0x704 */ int Unknown704;
    /* 0x708 */ int Unknown708;
    /* 0x70C */ char Unknown70C[0x30];
};

// The DNAS authentication error screen (retail vtable 0x004688E0, size 0x6E8).
class cFEStateAuthDNASError : public cUnknownFEStateNet {
public:
    cFEStateAuthDNASError(cUIEngine* engine, cUIState* parentState, int arg0, int arg1, int arg2);
    virtual ~cFEStateAuthDNASError();
    virtual bool func_001DE870();
    virtual void updateSkip();
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual int handleEvent(int event, void* data);

    /* 0x6D0 */ int Unknown6D0;
    /* 0x6D4 */ int Unknown6D4;
    /* 0x6D8 */ int Unknown6D8;
    /* 0x6DC */ char Unknown6DC[0xC];
};

// The DNAS authentication screen (retail vtable 0x004689F0).
class cFEStateAuthDNAS : public cUnknownFEStateNet {
public:
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual int handleEvent(int event, void* data);

    /* 0x6D0 */ char Unknown6D0[0x4];
    /* 0x6D4 */ cUIText* mpTextAuth;
    /* 0x6D8 */ cUIThing* mpTextCancel;
    /* 0x6DC */ cUIThing* mpXButton;
    /* 0x6E0 */ cUIThing* mpSubmitRect;
};

// The network configuration screen (retail vtable 0x00468B00, size 0x91C).
class cFEStateNetConfig : public cUnknownFEStateNet {
public:
    virtual int onWidgetPair(cUIPair* pair, unsigned int event);
    virtual int onWidgetListBox(cUIListBox* listBox, unsigned int event);

    /* 0x6D0 */ char Unknown6D0[0x4];
    /* 0x6D4 */ int Unknown6D4;
};

// An online screen with no known name (retail vtable 0x004687D0); derives from cUnknownFEStateNet46B6F8 (its
// constructor 0x001B6ED0 calls that class's).
class cUnknownFEStateNet4687D0 : public cUnknownFEStateNet46B6F8 {
public:
    virtual void onCreateScreen();
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001B70A8();
    void func_001B7778();

    /* 0x6D0 */ char Unknown6D0[0x10];
    /* 0x6E0 */ char Unknown6E0[0x11];
    /* 0x6F1 */ char Unknown6F1[0x11];
};

// Returns the index of c in the ten characters at D_00440F68, or -1.
int func_001B0F28(int c);

#endif /* FE_FESTATENETCONFIG_H */
