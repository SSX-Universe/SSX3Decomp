#ifndef FE_FESTATENETCONFIG_H
#define FE_FESTATENETCONFIG_H

#include "common.h"
#include "fe/festatenetbase.h"

class cUIText;
class cUIInput;
class cUIMenu;
class cUIListBox;
class cUIScreen;
class cUIScrollBar;
class cBEInterface;
class cBXString;

// The online screens' class names come from the memory tags their allocations pass (cFEStateAuthDNAS from
// the July 17 prototype). Only what decompiled code uses is declared.

// The challenge popup (retail vtable 0x00468E38; allocation tag "cFEStateChallengePopup").
class cFEStateChallengePopup : public cFEStateNet {
public:
    virtual bool onGainTransition(bool gain);
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual void updateSkip();
    // Slot 33, new in this class.
    virtual void func_001AF3E0(cUIState* state, unsigned int event);
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001AEC60(int arg);
    void func_001AF688();

    /* 0x6D0 */ int Unknown6D0;
};

// The challenge-received popup (retail vtable 0x00468D20, size 0x6D8).
class cFEStateChallengeReceivedPopup : public cFEStateNet {
public:
    cFEStateChallengeReceivedPopup(cUIEngine* engine, cUIState* parentState, const char* name);
    virtual bool onGainTransition(bool gain);
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual void updateSkip();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    // Slot 33, new in this class.
    virtual void func_001B0628(cUIState* state, unsigned int event);
    void func_001B0C08();
    void func_001B0E10();
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001B0850(cBEInterface* playerInterface, cUIScreen* screen);

    /* 0x6D0 */ cBXString mName;
    /* 0x6D4 */ int Unknown6D4;
};

// The online character select screen (retail vtable 0x00468C10, size 0x6E4).
class cFEStateOnlineCharacterSelect : public cFEStateNet {
public:
    cFEStateOnlineCharacterSelect(cUIEngine* engine);
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool gain);
    virtual void onUpdate();
    virtual bool onInputBegin(cUIInput* input);
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001B1F18(cUIState* state, unsigned int event);
    void func_001B1760(int index);
    void func_001B1808();
    void func_001B1B10(int selected, int unknown);
    void func_001B1B98(int index, int unknown, bool selected);

    /* 0x6D0 */ cUIListBox* Unknown6D0;
    /* 0x6D4 */ char Unknown6D4[0x4];
    /* 0x6D8 */ int Unknown6D8;
    /* 0x6DC */ int Unknown6DC;
    /* 0x6E0 */ int Unknown6E0;
};

// The online chat room (retail vtable 0x0046AE58, size 0x73C).
class cFEStateChatRoom : public cFEStateNet {
public:
    cFEStateChatRoom(cUIEngine* engine); // allocation tag "cFEStateChatRoom"
    virtual ~cFEStateChatRoom();
    virtual void onMenuGainFocus(cUIGroup* group);
    virtual void onGainFocus(cUIState* state);
    virtual bool onGainTransition(bool gain);
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual void updateSkip();
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001B3978(int arg);
    void func_001B2378(int arg);
    void func_001B35B0(cUIState* state, unsigned int event);
    void func_001B3760(cUIState* state, unsigned int event);
    void func_001B37D8(cUIState* state, unsigned int event);
    void func_001B3BF0();

    /* 0x6D0 */ char Unknown6D0[0x1C];
    /* 0x6EC */ cUIScrollBar* Unknown6EC;
    /* 0x6F0 */ char Unknown6F0[0x4];
    /* 0x6F4 */ cUIScrollBar* Unknown6F4;
    /* 0x6F8 */ char Unknown6F8[0x4];
    /* 0x6FC */ cUIMenu* Unknown6FC;
    /* 0x700 */ cUIMenu* Unknown700;
    /* 0x704 */ int Unknown704;
    /* 0x708 */ int Unknown708;
    /* 0x70C */ char Unknown70C[0x30];
};

// The DNAS authentication error screen (retail vtable 0x004688E0, size 0x6E8).
class cFEStateAuthDNASError : public cFEStateNet {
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

// The object the DNAS authentication screen drives (no source name).
struct tUnknownDNASAuth {
    ~tUnknownDNASAuth();
    void func_002563A8();

    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ int Unknown14;
};

// The DNAS authentication screen (retail vtable 0x004689F0).
class cFEStateAuthDNAS : public cFEStateNet {
public:
    virtual ~cFEStateAuthDNAS();
    virtual bool onInputBegin(cUIInput* input);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual int handleEvent(int event, void* data);

    /* 0x6D0 */ tUnknownDNASAuth* Unknown6D0;
    /* 0x6D4 */ cUIText* mpTextAuth;
    /* 0x6D8 */ cUIThing* mpTextCancel;
    /* 0x6DC */ cUIThing* mpXButton;
    /* 0x6E0 */ cUIThing* mpSubmitRect;
    /* 0x6E4 */ int Unknown6E4;
    /* 0x6E8 */ char Unknown6E8[0x14];
    /* 0x6FC */ char* Unknown6FC;
};

// The network configuration screen (retail vtable 0x00468B00, size 0x91C).
class cFEStateNetConfig : public cFEStateNet {
public:
    cFEStateNetConfig(cUIEngine* engine);
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual int onWidgetPair(cUIPair* pair, unsigned int event);
    virtual int onWidgetListBox(cUIListBox* listBox, unsigned int event);

    // Unnamed (see docs/unnamed_symbols.md).
    void func_001B4198();
    void func_001B47C0(int arg);
    void func_001B4C00(cUIState* state, unsigned int event);
    void func_001B4C40(cUIState* state, unsigned int event);
    void func_001B5268(int arg);
    void func_001B5CF8(cUIState* state, unsigned int event);

    /* 0x6D0 */ int Unknown6D0;
    /* 0x6D4 */ int Unknown6D4;
    /* 0x6D8 */ int Unknown6D8;
    /* 0x6DC */ char Unknown6DC[0x4];
    /* 0x6E0 */ int Unknown6E0;
    /* 0x6E4 */ cUIListBox* Unknown6E4;
    /* 0x6E8 */ cUIListBox* Unknown6E8;
    /* 0x6EC */ cUIThing* Unknown6EC;
    /* 0x6F0 */ char Unknown6F0[0x4];
    /* 0x6F4 */ cUIMenu* Unknown6F4;
    /* 0x6F8 */ int Unknown6F8;
    /* 0x6FC */ int Unknown6FC;
    /* 0x700 */ int Unknown700;
    /* 0x704 */ int Unknown704;
    /* 0x708 */ int Unknown708;
    /* 0x70C */ int Unknown70C;
    /* 0x710 */ int Unknown710;
    /* 0x714 */ int Unknown714;
    /* 0x718 */ int Unknown718;
    /* 0x71C */ char Unknown71C[0x200]; // size 0x91C (the allocation)
};

// An online screen with no known name (retail vtable 0x004687D0); derives from cUnknownFEStateNet46B6F8 (its
// constructor 0x001B6ED0 calls that class's).
class cUnknownFEStateNet4687D0 : public cUnknownFEStateNet46B6F8 {
public:
    cUnknownFEStateNet4687D0(cUIEngine* engine, cUIState* parentState, int unknown, const char* name,
                             const char* password);
    virtual void onCreateScreen();
    // Unnamed (see docs/unnamed_symbols.md).
    void func_001B70A8();
    void func_001B70D0(int arg);
    void func_001B7778();
    // Steps that move on according to the memory card request's state (D_004A33D0->State).
    void func_001B77A8();
    void func_001B77C8();
    void func_001B78F0();
    void func_001B7A08();
    void func_001B7A50();
    void func_001B7BC0();
    void func_001B7C28();
    void func_001B7C70();

    /* 0x6D0 */ char Unknown6D0[0x4];
    /* 0x6D4 */ int Unknown6D4;
    /* 0x6D8 */ char Unknown6D8[0x8];
    /* 0x6E0 */ char Unknown6E0[0x11];
    /* 0x6F1 */ char Unknown6F1[0x11];
    /* 0x702 */ char Unknown702[0x40E]; // size 0xB10 (the allocation)
};

// Returns the index of c in the ten characters at D_00440F68, or -1.
int func_001B0F28(int c);

#endif /* FE_FESTATENETCONFIG_H */
