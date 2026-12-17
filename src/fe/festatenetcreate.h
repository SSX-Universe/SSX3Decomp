#ifndef FE_FESTATENETCREATE_H
#define FE_FESTATENETCREATE_H
#pragma interface

#include "common.h"
#include "fe/festatenetbase.h"
#include "fe/festatenetmainmenu.h"
#include "online/lobbyman.h"

class cUIPair;
class cUIListBox;
class cUIMenu;
class cUIText;

// The online screens below are named from their retail allocation tags; the July 17 prototype has a vtable for each
// under the same name. The PSP build has none of them. Only what decompiled code uses is declared.

// "cFEStateLogin", 0x6D4 bytes.
class cFEStateLogin : public cFEStateNet {
public:
    virtual void updateSkip() {}
    virtual bool needsBuddyConnection() { return false; }
    cFEStateLogin() : cFEStateNet(0, 0) { Unknown6D0 = 0; }
    cFEStateLogin(cUIEngine* engine);
    virtual ~cFEStateLogin();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onNetEvent(int event, void* data); // descriptive name
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void setupHelp(cUIState* popup); // descriptive name
    // The class's one new slot (0x108).
    virtual void onNetConfigPopupEvent(cUIState* popup, unsigned int event);

    // Unnamed (see docs/unnamed_symbols.md).
    void onAccountMemPopupEvent(cUIState* popup, unsigned int event);
    void onNetworkSettingsPopupEvent(cUIState* popup, unsigned int event);

    /* 0x6D0 */ char* Unknown6D0;
};

// "cFEStateCreateStep1", 0x6F4 bytes.
class cFEStateCreateStep1 : public cFEStateNet {
public:
    virtual bool needsBuddyConnection() { return false; }
    cFEStateCreateStep1() : cFEStateNet(0, 0)
    {
        Unknown6EC = reinterpret_cast<void*>(1);
        mpContinueText = 0;
    }
    cFEStateCreateStep1(cUIEngine* engine, void* unknown);
    virtual ~cFEStateCreateStep1() {}
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual bool onGainTransition(bool first);
    virtual void onUpdate();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual int onNetEvent(int event, void* data); // descriptive name

    // Unnamed (see docs/unnamed_symbols.md).
    void onSaveAccountPopupEvent(cUIState* popup, unsigned int event);
    void onAccountMemPopupEvent(cUIState* popup, unsigned int event);
    bool isFormComplete();
    void takeKeyboardText(); // takes the keyboard popup's text
    void updateAccountName(); // descriptive name
    void updatePassword(); // descriptive name
    void updateConfirmPassword(); // descriptive name
    void updateEmail(); // descriptive name
    void updateInformList(); // descriptive name
    void updateShareInfoList(); // descriptive name
    void setClippedText(cUIText* text, const char* string);
    bool validateEmail(); // descriptive name
    bool validateAccountName(); // descriptive name
    bool validatePassword(); // descriptive name
    bool validateFields(); // descriptive name
    bool isEmailValid(const char* email); // true with both '@' and '.'
    bool isInRange(signed char value, signed char min, signed char max); // descriptive name
    void backupAccount(); // keeps the account's details to see later whether they changed
    void copyFieldsToAccount();
    void submitChanges(); // submits the changes, if there are any
    void checkAccountChanges(); // marks the account's changed details

    /* 0x6D0 */ tNetAccount* mpAccount;
    // Descriptive names: backupAccount's copies of the account details, which checkAccountChanges compares.
    /* 0x6D4 */ cBXString mOldPassword;
    /* 0x6D8 */ cBXString mOldConfirmPassword;
    /* 0x6DC */ cBXString mOldMail;
    /* 0x6E0 */ int mOldInform;
    /* 0x6E4 */ int mOldShareInfo;
    /* 0x6E8 */ int Unknown6E8;
    /* 0x6EC */ void* Unknown6EC; // the constructor's argument: picks the account and the hash name
    /* 0x6F0 */ cUIThing* mpContinueText; // "StaticContinue" (descriptive name)
};

// "cFEStateCreateStep2", 0x6E0 bytes.
class cFEStateCreateStep2 : public cFEStateNet {
public:
    virtual bool needsBuddyConnection() { return false; }
    cFEStateCreateStep2() : cFEStateNet(0, 0) {}
    virtual ~cFEStateCreateStep2() {}
    cFEStateCreateStep2(cUIEngine* engine);
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onNetEvent(int event, void* data); // descriptive name
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual void onPopupEvent(cUIState* popup, unsigned int event);

    // Unnamed (see docs/unnamed_symbols.md).
    void submitAccount(int unknown); // descriptive name
    void onAgePopupEvent(cUIState* popup, unsigned int event);
    void onSubmitPopupEvent(cUIState* popup, unsigned int event);
    void updateMonth(); // descriptive name
    void onSubmitError(void* data); // the lobby's replies
    void updateDay(); // descriptive name
    void updateYear(); // descriptive name
    void updateGender(); // descriptive name
    void updateLegalList(); // descriptive name
    bool isLeapYear(int year); // descriptive name
    int getDaysInMonth(int month, int year); // descriptive name
    bool validateFields(); // descriptive name
    void initMonthList(cUIListBox* list, int month); // fills the month list
    void initDayList(cUIListBox* list, int month, int year, int day); // fills the day list
    int checkAge(int age); // descriptive name
    int checkLegalAccepted(); // 1 once the legal terms are accepted; else a popup and 0
    bool isEmailValid(const char* email); // true with both '@' and '.'
    void initGenderList(cUIListBox* list, int gender); // fills the gender list
    void initYearList(cUIListBox* list, int year); // fills the year list
    void onVerifyPopupEvent(cUIState* popup, unsigned int event);
    void onAccountMemPopupEvent(cUIState* popup, unsigned int event);
    void onSaveAccountPopupEvent(cUIState* popup, unsigned int event);

    /* 0x6D0 */ tNetAccount* mpAccount;
    /* 0x6D4 */ int mScreenBuilt; // set once the screen is built; descriptive name
    /* 0x6D8 */ int Unknown6D8;
    /* 0x6DC */ int Unknown6DC;
};

// "cFEStateCreateDuplicate", 0x6E0 bytes.
class cFEStateCreateDuplicate : public cFEStateNet {
public:
    virtual bool needsBuddyConnection() { return false; }
    cFEStateCreateDuplicate() : cFEStateNet(0, 0) {}
    virtual ~cFEStateCreateDuplicate() {}
    cFEStateCreateDuplicate(cUIEngine* engine, tNetAccount* account);
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onNetEvent(int event, void* data); // descriptive name
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual void onPopupEvent(cUIState* popup, unsigned int event);

    // Unnamed (see docs/unnamed_symbols.md).
    void showSubmitting(); // descriptive name
    void submitPersona(const char* persona); // picks the persona name
    void fillNameChoices(); // descriptive name
    void onVerifyPopupEvent(cUIState* popup, unsigned int event);
    void onSaveAccountPopupEvent(cUIState* popup, unsigned int event);
    void onAccountMemPopupEvent(cUIState* popup, unsigned int event);

    /* 0x6D0 */ tNetAccount* mpAccount;
    /* 0x6D4 */ int Unknown6D4;
    /* 0x6D8 */ tNetAccount* Unknown6D8;
    /* 0x6DC */ char Unknown6DC[0x4];
};

// The default channel name the create-room popup starts with (unnamed global).
extern const char* kpLevelBeginner;
// The other channel names (unnamed globals).
extern const char* kpLevelElite;
extern const char* kpLevelAdvanced;
extern const char* kpLevelIntermediate;

// "cFEStateNetCreateRoomPopup", 0x6E8 bytes.
class cFEStateNetCreateRoomPopup : public cFEStateNet {
public:
    cFEStateNetCreateRoomPopup() : cFEStateNet(0, 0) {}
    cFEStateNetCreateRoomPopup(cUIEngine* engine, cUIState* parentState);
    virtual ~cFEStateNetCreateRoomPopup() {}
    virtual void onCreateScreen();
    virtual bool onLoseTransition() { return true; }
    virtual void onUpdate();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetPair(cUIPair* pair, unsigned int event);
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual int onNetEvent(int event, void* data); // descriptive name

    bool validateRoomName(); // false, with a popup, while the room has no name (unnamed)
    const char* getRoomName() { return mRoomName; }   
    const char* getChannelName() { return mChannelName; }
    const char* getPassword() { return mPassword; }   

    // Descriptive names, from the widgets and what the code does with them.
    /* 0x6D0 */ cUIThing* mpRoomNameInput; // "EnterRoomName"
    /* 0x6D4 */ cUIThing* mpPasswordInput; // "EnterPassword"
    /* 0x6D8 */ cUIThing* mpChannelListBox; // "LBChannelName"
    /* 0x6DC */ cBXString mRoomName; // the room name
    /* 0x6E0 */ cBXString mChannelName; // the channel name, from the LBChannelName list
    /* 0x6E4 */ cBXString mPassword; // the room password
};

// The lobby menu (allocation tag "cFEStateLobbyMenu", 0xB84 bytes). Only what decompiled code uses is declared.
class cFEStateLobbyMenu : public cFEStateNet {
public:
    cFEStateLobbyMenu() : cFEStateNet(0, 0) {} // never called; only #pragma implementation emits it
    cFEStateLobbyMenu(cUIEngine* engine);
    virtual ~cFEStateLobbyMenu();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual bool onGainTransition(bool first);
    virtual int onNetEvent(int event, void* data); // descriptive name
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetPair(cUIPair* pair, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void updateSkip();

    // Unnamed (see docs/unnamed_symbols.md).
    void onKeyboardDone(); // joins the room with the password typed in the keyboard popup
    void joinRoom(int room, const char* password); // joins the room at index
    void joinRoom(const char* room, const char* password); // joins a room, keeping the name as given
    void createRoom(const char* name, const char* unknown, const char* password); // creates a room
    void onRoomReply(int event, void* data); // descriptive name
    void onJoinRoomError(void* data);
    void onCreateRoomError(void* data);
    void onCreateRoomPopupEvent(cUIState* popup, unsigned int event); // the create-room popup's events
    void onRoomPasswordPopupEvent(cUIState* popup, unsigned int event); // the room password popup's events
    void showHighlight(cUIThing* pair); // shows the arrow of the given channel's pair
    void hideHighlights(); // hides every arrow
    void clampRoomSelection(); // restores the channel lists' selections
    void fillRoomLists(); // descriptive name
    void getSelectedRoom(cUIThing* pair); // descriptive name
    void updateRoomInfo(int room); // descriptive name
    void showRoomPlayers(int room); // fills the player list
    void showPlayerListArrows(); // shows the player list's scroll arrows

    // Descriptive names, from the widgets and what the code does with them.
    /* 0x6D0 */ cUIMenu* mpPlayersMenu; // "MenuPlayers"
    /* 0x6D4 */ cUIMenu* mpRoomMenusMenu; // "MenuRoomMenus"
    /* 0x6D8 */ cUIText* mpPlayerTexts[10]; // "TextPlayer%d"
    /* 0x700 */ cUIText* mpCreateRoomText; // "TextCreateRoom"
    /* 0x704 */ cUIText* mpInRoomText; // "3inroom"
    /* 0x708 */ cUIListBox* mChannelLists[4]; // descriptive name: Beginner, Voice, Advanced, Expert
    /* 0x718 */ cUIThing* mChannelPairs[4]; // descriptive name
    /* 0x728 */ cUIThing* mpPlayerUpArrow; // "player up"
    /* 0x72C */ cUIThing* mpPlayerDownArrow; // "player down"
    /* 0x730 */ cUIThing* mpChannelArrows[4]; // their arrows
    /* 0x740 */ cUIThing* mpChannelLocks[4]; // their locks
    /* 0x750 */ unsigned int mChannelSelection[4]; // the selected entry of each list
    /* 0x760 */ int Unknown760;
    /* 0x764 */ int Unknown764;
    /* 0x768 */ int Unknown768;
    /* 0x76C */ cBXString Unknown76C;
    /* 0x770 */ int mJoinedWithPassword; // set when a room is joined with a password; descriptive name
    /* 0x774 */ int Unknown774;
    /* 0x778 */ int mFirstPlayer; // the first player shown
    /* 0x77C */ int mNumPlayers; // the number of players
    /* 0x780 */ unsigned short mPasswordPrompt[0x200]; // the room password prompt
    /* 0xB80 */ cBXString mJoinRoomName; // the room being joined
};


// Out-of-line copies in inline/festatenetcreate_1DF780 (#pragma implementation).

inline cFEStateLobbyMenu::~cFEStateLobbyMenu()
{
}

#endif /* FE_FESTATENETCREATE_H */
