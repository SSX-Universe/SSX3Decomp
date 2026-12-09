#ifndef FE_FESTATENETACCOUNT_H
#define FE_FESTATENETACCOUNT_H

#pragma interface

#include "common.h"
#include "fe/festatenetbase.h"
#include "bx/bxstring.h"
#include "online/lobbyman.h"
#include "bx/bxvector.h"
#include "argb.h"

class cUIMenu;
class cUIThing;
class cUITextScroll;
class cFEStateNetHelpPopup;

// The account screens of the festatenetaccount unit, named from their retail allocation tags (the July 17 prototype
// has a vtable named cFEStateSelectPersona; the PSP build has neither class). Only what decompiled code uses is
// declared.

// What the buddy server answers a user search with (no source name).
struct tUnknownUserReply {
    /* 0x00 */ int Unknown00; // an event code, passed on to the base
    /* 0x04 */ char Unknown04[0x4];
    /* 0x08 */ cBXString Unknown08; // the user found, or a four-character error code
    /* 0x0C */ char Unknown0C[0x4];
    /* 0x10 */ int Unknown10;
};

// "cFEStateNetMessenger" (retail vtable 0x00467F28, constructor 0x001A3DC8), 0x6FC bytes; July 17 name.
class cFEStateNetMessenger : public cFEStateNet {
public:
    cFEStateNetMessenger();
    cFEStateNetMessenger(cUIEngine* engine, cUIState* parentState);
    virtual ~cFEStateNetMessenger();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual bool onInputBegin(cUIInput* input);
    virtual bool onLoseTransition();
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual void func_001DE868(cUIState* popup);
    virtual int func_001A8E40(int event, void* data);
    virtual void updateSkip();
    // The handlers of popups 0x809, 0x80B and 0x80C (unnamed).
    virtual void func_001A4928(cUIState* popup, unsigned int event);
    virtual void func_001A49A0(cUIState* popup, unsigned int event);
    virtual void func_001A4B20(cUIState* popup, unsigned int event);

    // Unnamed (see docs/unnamed_symbols.md).
    int func_001A4670(int index);
    int func_001A4740(int index);
    void func_001A4750();
    void func_001A4810(const char* name);
    void func_001A4CE8(tUnknownUserReply* reply);
    void func_001A4D90();
    void func_001A4E28(tUnknownUserReply* reply);
    int func_001A4FB0(int event, tUnknownUserReply* reply);
    void func_001A5128(int selected, int count);
    void func_001A52B0();
    void func_001A5450();
    void func_001A54D8();
    bool func_001A56D0(const char* name);
    int func_001A5768(const char* name);
    int func_001A5800(const cBXString& name);
    void func_001A5898();
    void func_001A5FB8(int selected);
    int func_001A6070(int index);
    void func_001A63C8(int index, int state);
    void func_001A6618(int index, const char* text, int miscData);
    void func_001A66A8(int index, bool selected);
    void func_001A6978();
    void func_001A6C40(int index);
    void func_001A6CA0();
    void func_001A6E70();
    void func_001A6F70();
    void func_001A7390(const char* record, bool unknown); // shows a buddy's presence
    void func_001A71B0(int row, const char* name, int index);

    /* 0x6D0 */ cBXString Unknown6D0; // the user found by a search
    /* 0x6D4 */ cBXString Unknown6D4; // the name searched for
    /* 0x6D8 */ int Unknown6D8; // the answer to the search
    /* 0x6DC */ int Unknown6DC; // the frame the list was last refreshed
    /* 0x6E0 */ cBXString Unknown6E0;
    /* 0x6E4 */ vector<cBXString*, BXAllocator<cBXString*> > Unknown6E4; // the buddy names
    /* 0x6F4 */ int Unknown6F4; // the list's scroll offset
    /* 0x6F8 */ int Unknown6F8; // the buddy to select
};

// "cFEStateReadMessagePopup" (retail vtable 0x00467E18, constructor 0x001A77A0), 0x6FC bytes; July 17 name.
class cFEStateReadMessagePopup : public cFEStateNet {
public:
    cFEStateReadMessagePopup();
    cFEStateReadMessagePopup(cUIEngine* engine, cUIState* parentState, const char* name);
    virtual ~cFEStateReadMessagePopup();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual bool onLoseTransition();
    virtual void onUpdate();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual int func_001A8E40(int event, void* data);
    virtual void updateSkip();

    // Unnamed (see docs/unnamed_symbols.md).
    void func_001A7DD8(const cPrivateMessage* message); // keeps the last 31 messages
    void func_001A7ED8(const char* text);         // adds the player's own message
    void func_001A7F78();                         // takes this sender's messages from the buddy list
    void func_001A81F0();                         // shows the messages

    /* 0x6D0 */ cBXString Unknown6D0; // the other player
    /* 0x6D4 */ int Unknown6D4;
    // The July 17 prototype's element type is const cPrivateMessage* and its allocator's is cBXString*.
    /* 0x6D8 */ vector<const cPrivateMessage*, BXAllocator<cBXString*> > Unknown6D8;
    /* 0x6E8 */ int Unknown6E8; // set until the messages are first shown
    /* 0x6EC */ tARGB Unknown6EC; // the chat text's colour
};

// Scrolls the chat window after its text is rebuilt (unnamed).
void func_001A83D8(cUITextScroll* scroll, int width, int numLines, int oldLineSize,
                   int oldSelected, int oldOffset, int first, int step);

// "cFEUseExistingAccount" (retail vtable 0x00469068, constructor 0x001AC010).
class cFEUseExistingAccount : public cFEStateNet {
public:
    cFEUseExistingAccount(); // the default constructor (never called)
    virtual bool func_001DE870(); // false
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
    cFEStateSelectPersona(); // the default constructor (never called)
    virtual void updateSkip(); // empty in retail
    virtual bool func_001DE870(); // false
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


// Out-of-line copies in inline/festatenetaccount_1E0880 (#pragma implementation).

inline cFEUseExistingAccount::cFEUseExistingAccount() : cFEStateNet(0, 0)
{
    Unknown6D0 = 0;
    mpTextForgotPassword = 0;
}

inline bool cFEUseExistingAccount::func_001DE870()
{
    return false;
}

inline cFEStateSelectPersona::cFEStateSelectPersona() : cFEStateNet(0, 0)
{
}

inline cFEStateSelectPersona::~cFEStateSelectPersona()
{
}

inline bool cFEStateSelectPersona::func_001DE870()
{
    return false;
}

inline void cFEStateSelectPersona::updateSkip()
{
}


// Out-of-line copies in inline/festatenetmainmenu_1E0E98 (#pragma implementation).

inline cFEStateNetMessenger::cFEStateNetMessenger() : cFEStateNet(0, 0) {}

inline bool cFEStateNetMessenger::onLoseTransition()
{
    return true;
}

inline bool cFEStateNetMessenger::onGainTransition(bool firstTime)
{
    updateSkip();
    return true;
}

inline cFEStateReadMessagePopup::cFEStateReadMessagePopup() : cFEStateNet(0, 0) {}

inline bool cFEStateReadMessagePopup::onLoseTransition()
{
    return true;
}

#endif /* FE_FESTATENETACCOUNT_H */
