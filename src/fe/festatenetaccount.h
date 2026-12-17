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

// What the buddy server answers a user search with (no source name). Laid out like online::FindPlayerEvent (event
// type and vtable, then its Persona, Room and Online members), whose descriptive names it takes.
struct tUserReply {
    /* 0x00 */ int Type; // an event code, passed on to the base
    /* 0x04 */ char Unknown04[0x4];
    /* 0x08 */ cBXString Persona; // the user found, or a four-character error code
    /* 0x0C */ char Unknown0C[0x4];
    /* 0x10 */ int Online;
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
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual int onNetEvent(int event, void* data); // descriptive name
    virtual void updateSkip();
    // The handlers of popups 0x809, 0x80B and 0x80C (unnamed).
    virtual void onUserFoundPopupEvent(cUIState* popup, unsigned int event); // descriptive name
    virtual void onBuddyOptionsPopupEvent(cUIState* popup, unsigned int event);
    virtual void onPlayerOptionsPopupEvent(cUIState* popup, unsigned int event);

    // Unnamed (see docs/unnamed_symbols.md).
    int getRowIconType(int index); // descriptive name
    int getListIndex(int index); // descriptive name
    void onKeyboardDone(); // descriptive name
    void findUser(const char* name); // descriptive name
    void onUserFound(tUserReply* reply); // descriptive name
    void showLookingForSelf(); // descriptive name
    void onUserNotFound(tUserReply* reply); // descriptive name
    int onUserReply(int event, tUserReply* reply); // descriptive name
    void setScrollButton(int selected, int count); // descriptive name
    void getNextBuddy(); // descriptive name
    void clearNames(); // descriptive name
    void addNewBuddies(); // descriptive name
    bool isNameListed(const char* name); // descriptive name
    int findName(const char* name); // descriptive name
    int findName(const cBXString& name); // descriptive name
    void sortNames(); // descriptive name
    void showXButton(int selected); // descriptive name
    int showBuddyInfo(int index); // descriptive name
    void showRowIcon(int index, int state); // descriptive name
    void setRowText(int index, const char* text, int miscData); // descriptive name
    void colourRow(int index, bool selected);
    void redrawList(); // descriptive name
    void setSelectedRow(int index); // descriptive name
    void updateNextHint(); // descriptive name
    void remOldBuddies(); // descriptive name
    void addMessageSenders();
    void showPresence(const char* record, bool unknown); // shows a buddy's presence
    void setRow(int row, const char* name, int index); // descriptive name

    // Descriptive names (no PSP or prototype names).
    /* 0x6D0 */ cBXString FoundUser; // the user found by a search
    /* 0x6D4 */ cBXString SearchName; // the name searched for
    /* 0x6D8 */ int FoundOnline; // the search answer's Online flag
    /* 0x6DC */ int LastRefresh; // the frame the list was last refreshed
    /* 0x6E0 */ cBXString ShownBuddy; // the buddy showBuddyInfo last showed
    /* 0x6E4 */ vector<cBXString*, BXAllocator<cBXString*> > Names; // the buddy names
    /* 0x6F4 */ int ScrollOffset; // the list's scroll offset
    /* 0x6F8 */ int PendingSelection; // the buddy to select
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
    virtual int onNetEvent(int event, void* data); // descriptive name
    virtual void updateSkip();

    // Unnamed (see docs/unnamed_symbols.md).
    void addMessage(const cPrivateMessage* message); // keeps the last 31 messages
    void addSentMessage(const char* text);         // adds the player's own message
    void collectMessages();                         // takes this sender's messages from the buddy list
    void updateText();                         // shows the messages

    // Descriptive names (no PSP or prototype names).
    /* 0x6D0 */ cBXString OtherPlayer; // the other player
    /* 0x6D4 */ int ScrollItem; // the menu's scroll position (onWidgetMenu)
    // The July 17 prototype's element type is const cPrivateMessage* and its allocator's is cBXString*.
    /* 0x6D8 */ vector<const cPrivateMessage*, BXAllocator<cBXString*> > Messages;
    /* 0x6E8 */ int FirstShow; // set until the messages are first shown
    /* 0x6EC */ tARGB TextColour; // the chat text's colour
};

// Scrolls the chat window after its text is rebuilt (unnamed).
void keepScrollPosition(cUITextScroll* scroll, int width, int numLines, int oldLineSize,
                   int oldSelected, int oldOffset, int first, int step);

// "cFEUseExistingAccount" (retail vtable 0x00469068, constructor 0x001AC010).
class cFEUseExistingAccount : public cFEStateNet {
public:
    cFEUseExistingAccount(); // the default constructor (never called)
    virtual bool needsBuddyConnection(); // false
    cFEUseExistingAccount(cUIEngine* engine);
    virtual ~cFEUseExistingAccount();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual int onNetEvent(int event, void* data); // descriptive name

    // Unnamed (see docs/unnamed_symbols.md). The three checks show a popup and return false when a field is empty.
    bool validatePassword(); // descriptive name
    bool validateAccountName(); // descriptive name
    long validateFields(); // descriptive name
    bool validateEmail(); // descriptive name
    void onEmailPopupEvent(cUIState* popup, unsigned int event);
    void onVerifyPopupEvent(cUIState* popup, unsigned int event);
    void onAccountMemPopupEvent(cUIState* popup, unsigned int event);
    void onSaveAccountPopupEvent(cUIState* popup, unsigned int event);
    void onKeyboardDone(); // descriptive name

    /* 0x6D0 */ int Unknown6D0;
    /* 0x6D4 */ int AskSaveAccount; // set while popup 0x82C is answered with 0x11; then the save-account popup opens (descriptive name)
    /* 0x6D8 */ int Request; // the request in flight (2, 3 or 4) (descriptive name)
    /* 0x6DC */ cBXString Email; // the e-mail address typed into popup 0x80F (descriptive name)
    /* 0x6E0 */ cUIThing* mpTextForgotPassword;
};

// "cFEStateSelectPersona" (retail vtable 0x00468F50, constructor 0x001AD130), 0x6D8 bytes.
class cFEStateSelectPersona : public cFEStateNet {
public:
    cFEStateSelectPersona(); // the default constructor (never called)
    virtual void updateSkip(); // empty in retail
    virtual bool needsBuddyConnection(); // false
    cFEStateSelectPersona(cUIEngine* engine);
    virtual ~cFEStateSelectPersona();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual int onNetEvent(int event, void* data); // descriptive name
    virtual void onDeletePersonaPopupEvent(cUIState* popup, unsigned int event); // slot 33

    // Unnamed (see docs/unnamed_symbols.md).
    void submitPersona(const char* name); // descriptive name
    void fillPersonaMenu(cUIMenu* menu); // descriptive name
    void onMessengerErrorPopupEvent(cUIState* popup, unsigned int event); // descriptive name
    void onPersonaError(void* data); // descriptive name

    /* 0x6D0 */ int CheckingName; // set while a new persona's name is checked (descriptive name)
    /* 0x6D4 */ int DeleteIndex; // the index of the persona to delete (descriptive name)
};


// Out-of-line copies in inline/festatenetaccount_1E0880 (#pragma implementation).

inline cFEUseExistingAccount::cFEUseExistingAccount() : cFEStateNet(0, 0)
{
    Unknown6D0 = 0;
    mpTextForgotPassword = 0;
}

inline bool cFEUseExistingAccount::needsBuddyConnection()
{
    return false;
}

inline cFEStateSelectPersona::cFEStateSelectPersona() : cFEStateNet(0, 0)
{
}

inline cFEStateSelectPersona::~cFEStateSelectPersona()
{
}

inline bool cFEStateSelectPersona::needsBuddyConnection()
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
