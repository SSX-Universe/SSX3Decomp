#ifndef FE_FESTATENETCREATE_H
#define FE_FESTATENETCREATE_H

#include "common.h"
#include "fe/festatenetbase.h"
#include "online/lobbyman.h"

class cUIPair;
class cUIText;

// The online screens below are named from their retail allocation tags; the July 17 prototype has a vtable for each
// under the same name. The PSP build has none of them. Only what decompiled code uses is declared.

// "cFEStateLogin", 0x6D4 bytes.
class cFEStateLogin : public cFEStateNet {
public:
    cFEStateLogin(cUIEngine* engine);
    virtual ~cFEStateLogin();
    virtual void onCreateScreen();
    virtual void onUpdate();

    /* 0x6D0 */ char* Unknown6D0;
};

// "cFEStateCreateStep1", 0x6F4 bytes.
class cFEStateCreateStep1 : public cFEStateNet {
public:
    cFEStateCreateStep1(cUIEngine* engine, void* unknown);
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual int func_001A8E40(int event, void* data);

    // Unnamed (see docs/unnamed_symbols.md).
    void func_001B91C8(cUIState* popup, unsigned int event);
    void func_001B92C8(cUIState* popup, unsigned int event);
    bool func_001B9558();
    void func_001B95C0();
    void func_001B9610();
    void func_001B9678();
    void func_001B96E0();
    void func_001B9740();
    void func_001B97B0();
    void func_001B9950(cUIText* text, const char* string);
    bool func_001B9B18();
    bool func_001B9D68();
    bool func_001B9FA0();
    bool func_001BA110();
    void func_001BA218();

    /* 0x6D0 */ tUnknownNetAccount* mpAccount;
    /* 0x6D4 */ cBXString Unknown6D4;
    /* 0x6D8 */ cBXString Unknown6D8;
    /* 0x6DC */ cBXString Unknown6DC;
    /* 0x6E0 */ int Unknown6E0;
    /* 0x6E4 */ int Unknown6E4;
    /* 0x6E8 */ char Unknown6E8[0x4];
    /* 0x6EC */ void* Unknown6EC; // the constructor's argument: picks the account and the hash name
    /* 0x6F0 */ int Unknown6F0;
};

// "cFEStateCreateStep2", 0x6E0 bytes.
class cFEStateCreateStep2 : public cFEStateNet {
public:
    cFEStateCreateStep2(cUIEngine* engine);
    virtual void onCreateScreen();
    virtual void onUpdate();

    // Unnamed (see docs/unnamed_symbols.md).
    void func_001BA9F8(int unknown);
    void func_001BB098(cUIState* popup, unsigned int event);
    void func_001BB0E8(cUIState* popup, unsigned int event);
    void func_001BB2D0();
    void func_001BB340();
    void func_001BB3B0();
    void func_001BB440();
    void func_001BB4B0();
    bool func_001BB968(int year);
    int func_001BB9B0(int month, int year);
    void func_001BBAA8();
    void func_001BBAC8(int unknown);
    void func_001BBC40(bool unknown);

    /* 0x6D0 */ tUnknownNetAccount* mpAccount;
    /* 0x6D4 */ int Unknown6D4; // set once the screen is built
    /* 0x6D8 */ char Unknown6D8[0x4];
    /* 0x6DC */ int Unknown6DC;
};

// "cFEStateCreateDuplicate", 0x6E0 bytes.
class cFEStateCreateDuplicate : public cFEStateNet {
public:
    cFEStateCreateDuplicate(cUIEngine* engine, tUnknownNetAccount* account);
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);

    // Unnamed (see docs/unnamed_symbols.md).
    void func_001BC290();
    void func_001BC400();
    void func_001BC728(cUIState* popup, unsigned int event);
    void func_001BC818(cUIState* popup, unsigned int event);
    void func_001BC990(cUIState* popup, unsigned int event);

    /* 0x6D0 */ tUnknownNetAccount* mpAccount;
    /* 0x6D4 */ char Unknown6D4[0x4];
    /* 0x6D8 */ tUnknownNetAccount* Unknown6D8;
    /* 0x6DC */ char Unknown6DC[0x4];
};

// "cFEStateNetCreateRoomPopup", 0x6E8 bytes.
class cFEStateNetCreateRoomPopup : public cFEStateNet {
public:
    cFEStateNetCreateRoomPopup(cUIEngine* engine, cUIState* parentState);
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual int onWidgetPair(cUIPair* pair, unsigned int event);

    /* 0x6D0 */ char Unknown6D0[0xC];
    /* 0x6DC */ cBXString Unknown6DC;
    /* 0x6E0 */ cBXString Unknown6E0;
    /* 0x6E4 */ cBXString Unknown6E4;
};

// The online main menu (allocation tag "cFEStateOnlineMainMenu", 0x6D0 bytes: the base's size). Only what decompiled
// code uses is declared.
class cFEStateOnlineMainMenu : public cFEStateNet {
public:
    cFEStateOnlineMainMenu(cUIEngine* engine);
    virtual void onCreateScreen();
    virtual void onUpdate();
};

// The lobby menu (allocation tag "cFEStateLobbyMenu", 0xB84 bytes). Only what decompiled code uses is declared.
class cFEStateLobbyMenu : public cFEStateNet {
public:
    cFEStateLobbyMenu(cUIEngine* engine);
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void updateSkip();

    /* 0x6D0 */ char Unknown6D0[0x4B4];
};

#endif /* FE_FESTATENETCREATE_H */
