#ifndef FE_FESTATENETCONFIG_H
#define FE_FESTATENETCONFIG_H

#pragma interface

#include "common.h"
#include "fe/festatenetbase.h"
#include "online/dnasman.h"
#include "argb.h"

class cUIText;
class cUIInput;
class cUIMenu;
class cUIListBox;
class cUIScreen;
class cUIScrollBar;
class cBEInterface;
class cBXString;
class cUITextScroll;
struct tNetPlayer;
struct tChatMessage;

// Which of the challenge popup's rule list boxes an event allows (no source name). Size 0x10.
struct tChallengeEventOptions {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ int Unknown04;
    /* 0x8 */ int Unknown08;
    /* 0xC */ int Unknown0C;
};
extern tChallengeEventOptions kChallengeEventOptions_Default; // the first per-event table
// The other per-event tables (fe/festatenetchallenge; no source names).
extern tChallengeEventOptions kChallengeEventOptions1;
extern tChallengeEventOptions kChallengeEventOptions2;
extern tChallengeEventOptions kChallengeEventOptions3;
extern tChallengeEventOptions kChallengeEventOptions4;
extern tChallengeEventOptions kChallengeEventOptions5;
// The riders' widget name prefixes (fe/festatenetchallenge).
extern const char* kOnlineRiderWidgetPrefixes[30];
// Widget names whose first character is overwritten with the stat's digit (fe/festatenetchallenge).
extern char D_00441340[16]; // "0LeftValue"
extern char D_00441350[16]; // "0RightValue"
extern char D_00441360[24]; // "0LeftAttribute"
extern char D_00441378[24]; // "0RightAttribute"
// The netconfig path of each memory card slot, the network adaptor's name, and the memory card and port the
// network configuration is read from (fe/festatenetconfig).
extern const char* kNetConfigPaths[2];
extern const char* kpNetAdaptorName;
extern class cMemCard* gpNetConfigMemCard;
extern int gNetConfigMemCardPort;

// The online screens' class names come from the memory tags their allocations pass (cFEStateAuthDNAS from
// the July 17 prototype). Only what decompiled code uses is declared.

// The challenge popup (retail vtable 0x00468E38; allocation tag "cFEStateChallengePopup").
class cFEStateChallengePopup : public cFEStateNet {
public:
    cFEStateChallengePopup(); // the default constructor (never called)
    cFEStateChallengePopup(cUIEngine* engine, cUIState* parentState);
    virtual ~cFEStateChallengePopup();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
    virtual int onNetEvent(int event, void* data); // descriptive name
    virtual bool onGainTransition(bool gain);
    virtual bool onLoseTransition();
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void updateSkip();
    // Slot 33, new in this class.
    virtual void onChallengeErrorPopupEvent(cUIState* state, unsigned int event); // descriptive name
    // Unnamed (see docs/unnamed_symbols.md).
    void lockSettings(bool locked); // descriptive name
    void showChallengeOptions();
    void applySettings(); // writes the chosen settings to the back end
    void setRankedSettings(bool ranked); // descriptive name
    void showArrows(cUIThing* widget, bool visible); // descriptive name
    void fillSettingsText(class cBENewRaceInterface* newRace, cUIScreen* screen); // fills the settings
    void showChallengeSent(); // shows that the challenge was sent

    // mpRankedGameListBox is named by a July 17 assert in festatenetchallenge.cpp; the other list boxes and members
    // have descriptive names after it, from their widgets (ListBoxCPURiders, ListBoxPowerUps, ...).
    /* 0x6D0 */ bool mChallengeSent; // set while the challenge is sent (a 4-byte PS2 bool)
    /* 0x6D4 */ int Unknown6D4;
    /* 0x6D8 */ const tChallengeEventOptions* mpEventOptions; // a per-event table at 0x00441268
    /* 0x6DC */ cUIListBox* mpRankedGameListBox; // ranked or not
    /* 0x6E0 */ cUIListBox* mpCPURidersListBox; // the number of AI riders
    /* 0x6E4 */ cUIListBox* mpPowerUpsListBox; // rule bit 8
    /* 0x6E8 */ cUIListBox* mpMultipliersListBox; // rule bit 6
    /* 0x6EC */ cUIListBox* mpPointIconsListBox; // rule bit 7
};

// The challenge-received popup (retail vtable 0x00468D20, size 0x6D8).
class cFEStateChallengeReceivedPopup : public cFEStateNet {
public:
    cFEStateChallengeReceivedPopup(); // the default constructor (never called)
    cFEStateChallengeReceivedPopup(cUIEngine* engine, cUIState* parentState, const char* name);
    virtual ~cFEStateChallengeReceivedPopup();
    virtual void onCreateScreen();
    virtual int onNetEvent(int event, void* data); // descriptive name
    virtual bool onGainTransition(bool gain);
    virtual bool onLoseTransition();
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual void updateSkip();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    // Slot 33, new in this class.
    virtual void onChallengeErrorPopupEvent(cUIState* state, unsigned int event); // descriptive name
    void showWaitingForPlayer(); // descriptive name
    void hideWaitingForPlayer(); // descriptive name
    void declineChallenge(); // descriptive name
    // Unnamed (see docs/unnamed_symbols.md).
    void fillSettingsText(cBEInterface* playerInterface, cUIScreen* screen); // descriptive name

    /* 0x6D0 */ cBXString mName;
    /* 0x6D4 */ int Unknown6D4;
};

// The online character select screen (retail vtable 0x00468C10, size 0x6E4).
class cFEStateOnlineCharacterSelect : public cFEStateNet {
public:
    cFEStateOnlineCharacterSelect(); // the default constructor (never called)
    virtual ~cFEStateOnlineCharacterSelect();
    cFEStateOnlineCharacterSelect(cUIEngine* engine);
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool gain);
    virtual void onUpdate();
    virtual bool onInputBegin(cUIInput* input);
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual void setupHelp(cUIState* popup); // fills the help popup
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onNetEvent(int event, void* data); // descriptive name
    // Unnamed (see docs/unnamed_symbols.md).
    void onAbortPopupEvent(cUIState* state, unsigned int event);
    void showOpponentChar(int index); // descriptive name
    // Moves the player's or the opponent's frame two draw layers up (selected) or down.
    void raiseFrame(bool selected, bool opponent);
    void showPlayerName(); // descriptive name
    void updateRiderFrames(int selected, int unknown); // descriptive name
    void showRiderFrame(int index, int unknown, bool selected); // descriptive name

    /* 0x6D0 */ cUIListBox* Unknown6D0;
    /* 0x6D4 */ char Unknown6D4[0x4];
    /* 0x6D8 */ int Unknown6D8;
    /* 0x6DC */ int Unknown6DC;
    /* 0x6E0 */ int Unknown6E0;
};

// The online chat room (retail vtable 0x0046AE58, size 0x73C).
class cFEStateChatRoom : public cFEStateNet {
public:
    cFEStateChatRoom(); // the default constructor (never called)
    cFEStateChatRoom(cUIEngine* engine); // allocation tag "cFEStateChatRoom"
    virtual ~cFEStateChatRoom();
    virtual void onMenuGainFocus(cUIGroup* group);
    virtual bool onInputBegin(cUIInput* input);
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onGainFocus(cUIState* state);
    virtual bool onGainTransition(bool gain);
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual void updateSkip();
    virtual void setupHelp(cUIState* popup); // fills the help popup
    virtual int onNetEvent(int event, void* data); // descriptive name
    // Unnamed (see docs/unnamed_symbols.md).
    void addChatMessage(tChatMessage* message); // adds "name: text" to the chat window
    void onKeyboardDone(); // descriptive name
    void fillPlayerRow(int item, bool unknown); // for the entry of "PlayerListItem00" to "05"
    // Selects the named player in PlayerListMenu.
    void selectPlayer(const char* name); // descriptive name
    void fillPlayerList(int arg); // descriptive name
    void onPlayerOptionsPopupEvent(cUIState* state, unsigned int event);
    void onChallengeSentPopupEvent(cUIState* state, unsigned int event); // descriptive name
    void onChallengeReceivedPopupEvent(cUIState* state, unsigned int event); // descriptive name
    void updatePlayerList(); // descriptive name
    void showPlayerInfo(int player); // descriptive name

    // Descriptive names, from the widgets.
    /* 0x6D0 */ cUIThing* mpQualityIcons[6]; // the connection quality icons "quality1" to "quality6"
    /* 0x6E8 */ cUIThing* mpRoomNameText;    // "TextRoomName"
    /* 0x6EC */ cUIScrollBar* Unknown6EC;
    /* 0x6F0 */ cUITextScroll* mpChatTextScroll; // the chat window
    /* 0x6F4 */ cUIScrollBar* mpChatScrollBar; // "slider2", the chat window's
    /* 0x6F8 */ int Unknown6F8;
    /* 0x6FC */ cUIMenu* mpMenus[2]; // "PlayerListMenu" and "MenuChat"
    /* 0x704 */ int mMenuSelection[2]; // the entry selected in each menu
    /* 0x70C */ char mRoomName[0x20]; // the room's name
    /* 0x72C */ tARGB mChatColour; // the chat window's colour
};

// The DNAS authentication error screen (retail vtable 0x004688E0, size 0x6E8).
class cFEStateAuthDNASError : public cFEStateNet {
public:
    cFEStateAuthDNASError(); // the default constructor (never called)
    cFEStateAuthDNASError(cUIEngine* engine, cUIState* parentState, const unsigned short* body,
                          const unsigned short* footer, const unsigned short* title);
    virtual ~cFEStateAuthDNASError();
    virtual bool needsBuddyConnection();
    virtual void updateSkip();
    virtual void onCreateScreen();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual bool onGainTransition(bool gaining);
    virtual bool onLoseTransition();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual int handleEvent(int event, void* data);

    /* 0x6D0 */ const unsigned short* mpBodyString; // shown in mpBody; descriptive name
    /* 0x6D4 */ const unsigned short* mpFooterString; // shown in mpFooter; descriptive name
    /* 0x6D8 */ const unsigned short* mpTitleString; // shown in mpTitle; descriptive name
    /* 0x6DC */ cUIThing* mpFooter;
    /* 0x6E0 */ cUIThing* mpBody;
    /* 0x6E4 */ cUIThing* mpTitle;
};

// The DNAS authentication screen (retail vtable 0x004689F0).
class cFEStateAuthDNAS : public cFEStateNet {
public:
    cFEStateAuthDNAS(); // the default constructor (never called)
    virtual bool needsBuddyConnection(); // false
    virtual void updateSkip(); // empty in retail
    cFEStateAuthDNAS(cUIEngine* engine, cUIState* parentState);
    virtual ~cFEStateAuthDNAS();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual bool onGainTransition(bool gaining);
    virtual bool onInputBegin(cUIInput* input);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int data);
    virtual int handleEvent(int event, void* data);
    bool onLoseTransition();

    /* 0x6D0 */ tDNASAuth* mpAuth; // descriptive name
    /* 0x6D4 */ cUIText* mpTextAuth;
    /* 0x6D8 */ cUIThing* mpTextCancel;
    /* 0x6DC */ cUIThing* mpXButton;
    /* 0x6E0 */ cUIThing* mpSubmitRect;
    /* 0x6E4 */ int Unknown6E4;
    /* 0x6E8 */ char Unknown6E8[0xC];
    /* 0x6F4 */ int Unknown6F4;
    /* 0x6F8 */ int Unknown6F8;
    /* 0x6FC */ unsigned short* Unknown6FC;
};

// The network configuration screen (retail vtable 0x00468B00, size 0x91C).
class cFEStateNetConfig : public cFEStateNet {
public:
    cFEStateNetConfig(); // the default constructor (never called)
    virtual void updateSkip(); // empty in retail
    virtual bool needsBuddyConnection(); // false
    cFEStateNetConfig(cUIEngine* engine);
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual int onWidgetPair(cUIPair* pair, unsigned int event);
    virtual int onWidgetListBox(cUIListBox* listBox, unsigned int event);
    virtual ~cFEStateNetConfig();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void setupHelp(cUIState* popup); // fills the help popup
    virtual void onUpdate(); // slot 12 (+0x60)
    virtual void onWidgetCreate(cUIThing* widget); // slot 18 (+0x90)
    virtual int onNetEvent(int event, void* data); // slot 31 (+0xF8)

    // Unnamed (see docs/unnamed_symbols.md).
    void func_001B4198();
    void checkCard();
    // Shows the popup of the given id (miMiscData) and kind; arg is -1 when unused.
    void showCardPopup(int id, int kind, int arg); // descriptive name
    void readNetSettings(); // descriptive name
    void showCardResult(int result);
    void showConfigLists(int arg);
    // onPopupEvent's handlers by popup id.
    void onVerifyPopupEvent(cUIState* state, unsigned int event);
    void onDisconnectPopupEvent(cUIState* state, unsigned int event);
    void onAuthPopupEvent(cUIState* state, unsigned int event);
    void onLoginPopupEvent(cUIState* state, unsigned int event);
    void onNetGuiPopupEvent(cUIState* state, unsigned int event);
    void showCheckingCard(int arg); // descriptive name
    void onCardNotDetectedPopupEvent(cUIState* state, unsigned int event); // descriptive name
    void onRetryCardPopupEvent(cUIState* state, unsigned int event);
    void recheckCard(int arg);
    void onClosePopupEvent(cUIState* state, unsigned int event);
    void onCardChecked(); // descriptive name
    void startConnecting();

    // mpDeviceListBox ("LBAdapters") is named by a July 17 assert; the other widgets have descriptive names after
    // it, from their widget names.
    /* 0x6D0 */ int mCurrentSetting; // the entry selected in LBSettings (descriptive name)
    /* 0x6D4 */ int Unknown6D4;
    /* 0x6D8 */ int Unknown6D8;
    /* 0x6DC */ int Unknown6DC;
    /* 0x6E0 */ int Unknown6E0;
    /* 0x6E4 */ cUIListBox* mpDeviceListBox;
    /* 0x6E8 */ cUIListBox* mpSettingsListBox;
    /* 0x6EC */ cUIThing* mpSettingsPair;
    /* 0x6F0 */ int Unknown6F0;
    /* 0x6F4 */ cUIMenu* mpConfigMenu;
    /* 0x6F8 */ cUIThing* mpConfigRectangle;
    /* 0x6FC */ cUIThing* mpNoConfiguration;
    /* 0x700 */ int Unknown700;
    /* 0x704 */ unsigned short* mpErrorMessage; // the error popup's message; descriptive name
    /* 0x708 */ int Unknown708;
    /* 0x70C */ int Unknown70C;
    /* 0x710 */ unsigned short* Unknown710;
    /* 0x714 */ unsigned short* Unknown714;
    /* 0x718 */ unsigned short* Unknown718;
    /* 0x71C */ unsigned short mCheckingCardMessage[0x100]; // the "checking the memory card" message; descriptive name
};

// The account screen ("cFEStateNetAccountMem": the allocation tag at every new of it; July 17 has its vtable). Retail
// vtable 0x004687D0; derives from cFEBlankPopup (its constructor 0x001B6ED0 calls that class's).
class cFEStateNetAccountMem : public cFEBlankPopup {
public:
    cFEStateNetAccountMem(cUIEngine* engine, cUIState* parentState, int unknown, const char* name,
                             const char* password);
    virtual ~cFEStateNetAccountMem();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool gained);
    virtual bool onLoseTransition(); // inline in July 17 (copy at 0x001E0C98)
    virtual int handleEvent(int event, void* data); // passes events to the screen that opened it
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onUpdate();
    // Maps a popup option code to the step that follows it (unnamed).
    int getStepForOption(int code);
    // Builds the memory card message for the current step into mPopupMessage (both unnamed).
    void buildNoCardMessage();
    void buildCardFailedMessage();
    // Shows the popup for a memory card result (unnamed).
    void showCardError(int result); // descriptive name
    // Shows a popup with up to two options (0 for none), and an optional title and message.
    void showCardPopup(int id, int defaultOption, unsigned int option0, unsigned int option1,
                       const unsigned short* title, const unsigned short* message);
    // Unnamed (see docs/unnamed_symbols.md).
    void clearLoginDetails();
    void setStep(int arg); // descriptive name
    void storeLoginDetails();
    // Steps that move on according to the memory card request's state (SharedLoginMan->State).
    void updateStart();
    void updateLoad();
    void updateLoadForSave();
    void updateSave();
    void updateLoadForCreate();
    void updateFormat();
    void updateCreate();
    void updateLoadForDelete();
    void updateDelete();
    void updateDeleteForReplace();
    void updateReplaceCreate();

    /* 0x6D0 */ int mPopupCloseEvent; // the event passed to the opening screen when its popup closes; descriptive name
    /* 0x6D4 */ int Unknown6D4;
    /* 0x6D8 */ int Unknown6D8;
    /* 0x6DC */ int mCardStep; // the step the memory card messages depend on; descriptive name
    /* 0x6E0 */ char Unknown6E0[0x11];
    /* 0x6F1 */ char Unknown6F1[0x11];
    /* 0x702 */ unsigned short mPopupMessage[0x201]; // the popup's message; descriptive name
    /* 0xB04 */ int UnknownB04;
    /* 0xB08 */ int UnknownB08;
    /* 0xB0C */ int UnknownB0C; // size 0xB10 (the allocation)
};

// Shows a player's connection quality (unnamed).
void fillConnectionQuality(cUIScreen* screen, tNetPlayer* player);

// Splits "<level>.<name>" and writes the localised level, a space and the name (unnamed).
void formatPlayerLevel(const char* source, unsigned short* dest);

// Returns the index of c in the ten characters at kCharSelectOrder, or -1.
int getCharSelectIndex(int c);


// Out-of-line copies in inline/festatenetconfig_1DF580 (#pragma implementation).

inline cFEStateChatRoom::cFEStateChatRoom() : cFEStateNet(0, 0)
{
    Unknown6F8 = 0;
}

inline void cFEStateChatRoom::onMenuGainFocus(cUIGroup* group)
{
}


// Out-of-line copies in inline/festatenetconfig_1E0950 (#pragma implementation).

inline cFEStateChallengePopup::cFEStateChallengePopup()
    : cFEStateNet(0, 0), mChallengeSent(false), mpEventOptions(&kChallengeEventOptions_Default)
{
}

inline cFEStateChallengePopup::~cFEStateChallengePopup()
{
    static_cast<cFEStateNet*>(mpParentState)->updateSkip();
}

inline bool cFEStateChallengePopup::onLoseTransition()
{
    return true;
}

inline cFEStateChallengeReceivedPopup::cFEStateChallengeReceivedPopup() : cFEStateNet(0, 0)
{
}

inline cFEStateChallengeReceivedPopup::~cFEStateChallengeReceivedPopup()
{
    static_cast<cFEStateNet*>(mpParentState)->updateSkip();
}

inline bool cFEStateChallengeReceivedPopup::onLoseTransition()
{
    return true;
}

inline cFEStateOnlineCharacterSelect::cFEStateOnlineCharacterSelect() : cFEStateNet(0, 0)
{
    Unknown6DC = 0;
}

inline cFEStateOnlineCharacterSelect::~cFEStateOnlineCharacterSelect()
{
}

inline cFEStateNetConfig::cFEStateNetConfig() : cFEStateNet(0, 0)
{
    mCurrentSetting = 0;
    Unknown6D4 = 0;
    Unknown6D8 = 0;
    Unknown6DC = 0;
    mpDeviceListBox = 0;
    mpSettingsListBox = 0;
    Unknown6F0 = 0;
    mpConfigMenu = 0;
    mpConfigRectangle = 0;
    mpNoConfiguration = 0;
    Unknown700 = 0;
    mpErrorMessage = 0;
    Unknown710 = 0;
    Unknown714 = 0;
    Unknown718 = 0;
}

inline void cFEStateNetConfig::updateSkip()
{
}

inline bool cFEStateNetConfig::needsBuddyConnection()
{
    return false;
}

inline cFEStateAuthDNAS::cFEStateAuthDNAS() : cFEStateNet(0, 0)
{
    Unknown6F4 = 2;
    Unknown6F8 = 0x1E;
    mpAuth = 0;
    mpTextAuth = 0;
    Unknown6E4 = 0;
    Unknown6FC = 0;
}

inline bool cFEStateAuthDNAS::onGainTransition(bool gaining)
{
    return true;
}

inline bool cFEStateAuthDNAS::onLoseTransition()
{
    return true;
}

inline void cFEStateAuthDNAS::updateSkip() {}

inline bool cFEStateAuthDNAS::needsBuddyConnection()
{
    return false;
}

inline cFEStateAuthDNASError::cFEStateAuthDNASError() : cFEStateNet(0, 0)
{
    mpBodyString = 0;
    mpFooterString = 0;
    mpTitleString = 0;
}

inline bool cFEStateAuthDNASError::onLoseTransition() {
    return true;
}

inline void cFEStateAuthDNASError::updateSkip()
{
}

inline bool cFEStateAuthDNASError::needsBuddyConnection()
{
    return false;
}

inline bool cFEStateNetAccountMem::onGainTransition(bool gained)
{
    return true;
}

inline bool cFEStateNetAccountMem::onLoseTransition() {
    return true;
}

#endif /* FE_FESTATENETCONFIG_H */
