#ifndef FE_FESTATENETBASE_H
#define FE_FESTATENETBASE_H

#pragma interface

#include "common.h"
#include "fe/festate.h" // for the headers that include this one
#include "ui/uistate.h"
#include "bx/bxstring.h"
#include "bx/bxlist.h"
#include "online/event.h"

class cUIThing;
class cScreenPopup;
class cTextureElement;
class cUIText;
class cUIListBox;

// The base class of the online front-end screens (retail vtable 0x0046B808; 0x0046B6F8 is an intermediate class).
// Named from the July 17 prototype, whose cFEStateNet constructor (0x001D6890 there, vtable _vt$11cFEStateNet) has
// the same shape (list link, then a 0xC-byte allocation into the last member) and whose cFEStateOnlineMainMenu derives
// from it directly. That build also has inline getFEPath() and isProcessingEvents() const.
// It derives from cUIState, not cFEState: retail's destructor goes straight to ~cUIState without storing cFEState's
// vtable, and its vtable keeps cUIState::onLoseFocus.
// Size 0x6D0; only what decompiled code uses is declared.
class cFEStateNet : public cUIState {
protected:
    // The default constructor (retail has an out-of-line copy at 0x001DE7B0 that nothing calls), also used by the
    // derived classes whose constructors aren't declared yet. Defined in src/inline/festatenetbase_1DE7B0.cpp, not
    // here: its " " literal, parsed in every unit that includes this header, moves those units' .sdata globals into
    // .text in the asm build.
    cFEStateNet();

public:
    // True on the online path (gFEPath == 1).
    bool fePathIsOnline();
    // Unnamed, with no callers (see docs/unnamed_symbols.md).
    static int getFEPath(); // July 17 name; returns the front end's path (gFEPath)
    void func_001DE890();       // sets Unknown6B0
    void setPlayerOptionsShown(int value); // sets PlayerOptionsShown
    cFEStateNet(cUIEngine* engine, cUIState* parentState);
    virtual ~cFEStateNet();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
    virtual bool onGainTransition(bool firstTime); // returns false
    virtual bool onInputBegin(cUIInput* input); // returns IgnoreInput
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int handleEvent(int event, void* data);
    // The base's own slots after cUIState's (0xCC-0x104). updateSkip comes from the derived screens' sibling
    // vtables (reward galleries); treat that name as unconfirmed.
    virtual void setupHelp(cUIState* popup); // onWidgetEvent passes its help popup
    // Screens pushed through gotoState pass here first; returns null when the state was thrown away.
    virtual cUIState* checkConnection(cUIState* state); // descriptive name
    virtual void updateNotifyHints(); // screen set-up (named getTextureElement from reward-gallery vtables before; the body disagrees)
    virtual void blinkNotifyHints(); // screen set-up (likewise named allocRewards before)
    // True here, false on the Blank screen and the DNAS error screen; updateSkip picks the buddy presence from it.
    virtual bool needsBuddyConnection(); // descriptive name
    virtual int canProcessEvents(); // nonzero while events can be processed
    virtual int onNetEvent(int event, void* data); // the events common to the online screens (0xDC-0x116)
    virtual void updateSkip();
    void queueEvent(online::Event* event); // descriptive name
    // Pushes popup onto the state stack from the bottom state of this one's parent chain.
    bool gotoState(cUIState* popup); // descriptive name
    // The state's popup (allocation tag "createPopup"): made on first use, otherwise its info is cleared.
    cScreenPopup* createPopup();
    // onPopupEvent's handlers (unnamed): onStoredPopupEvent for the popup in KeyboardPopup, the others by popup id
    // (miMiscData 0x832-0x83E), onDefaultPopupEvent for any other.
    void onStoredPopupEvent(cUIState* state, unsigned int event);
    void onLoginPopupEvent(cUIState* state, unsigned int event);
    void onOnlineCharSelectPopupEvent(cUIState* state, unsigned int event);
    void onChallengePopupEvent(cUIState* state, unsigned int event); // descriptive name
    void onReturnPopupEvent(cUIState* state, unsigned int event);
    void onWaitPlayerPopupEvent(cUIState* state, unsigned int event); // descriptive name
    void onReloginPopupEvent(cUIState* state, unsigned int event);
    void onNetConfigPopupEvent(cUIState* state, unsigned int event);
    void onDefaultPopupEvent(cUIState* state, unsigned int event);
    // Writes one '*' per character of text (at least one space) into MaskedText (unnamed).
    void maskPassword(const char* text); // descriptive name
    void showConnectionLost(); // unnamed
    void onChallengeError(); // descriptive name; empty in retail (in the festatenetaccount unit)
    // Unnamed (see docs/unnamed_symbols.md).
    void showNetInterrupted(); // descriptive name
    const unsigned short* getErrorMessage(const struct tNetErrorReply* reply); // an error's message
    void fillLobbyErrorPopup(cScreenPopup*& popup, cUIState* state, void* data); // fills the popup for an event
    void setSelectedPlayer(const char* text);
    const char* getSelectedPlayer();
    void fillYesNoList(cUIListBox* list, int no); // descriptive name
    void fillOnOffList(cUIListBox* list, int off); // fills an on/off list box
    void openMessenger();                          // opens the messenger
    void showWaitPlayerPopup(); // descriptive name
    void showChallengeErrorPopup(int event);
    void showChallengeEndedPopup(int event);
    void showPlayerOptions(const char* name, int unknown);
    void refreshPlayerOptions(const char* name, int unknown);
    void fillPlayerOptions(cScreenPopup* popup, const char* name, int unknown, int selected);
    void readOrSendMessage(const char* name, cUIState* popup, unsigned int event); // popup and event are unused
    void challengePlayer(const char* name, cUIState* popup, unsigned int event, int unknown);
    void toggleBlocked(const char* name, int* result);
    void toggleBuddy(const char* name, int* result);
    void showMaxBuddiesPopup(); // descriptive name
    // Open a keyboard popup (stored in KeyboardPopup) that edits input for target, under the given title (unnamed).
    void openKeyboard(cUIText* target, const char* title, const char* input, bool password, int miscData,
                       int maxChars);
    void openKeyboard(cUIText* target, const unsigned short* title, const char* input, bool password, int miscData,
                       int maxChars);
    void openKeyboard(cUIText* target, unsigned int titleID, const char* input, bool password, int miscData,
                       int maxChars);
    void openKeyboard(cUIText* target, bool password, int miscData, int maxChars); // descriptive name
    // Pushes popup on the UI stack, or redraws it if it is already showing (unnamed).
    void showPopup(cScreenPopup* popup); // descriptive name
    // The message text of an error reply, or null (data as onNetEvent's).

    // Descriptive names (no PSP or prototype names).
    /* 0x048 */ int GainedFocus; // set to 1 by onGainFocus; canProcessEvents waits for it
    /* 0x04C */ int LastHintUpdate; // the frame updateNotifyHints last ran
    /* 0x050 */ int MessageHintStart; // the frame messages started waiting (0: none), for blinkNotifyHints
    /* 0x054 */ int ChallengeHintStart; // the frame challenges started waiting (0: none)
    /* 0x058 */ bool IgnoreInput; // set when the connection popups drop back to an earlier screen; onInputBegin returns it
    /* 0x05C */ char MaskedText[0x40]; // the last string maskPassword masked
    /* 0x09C */ char MessageBuffer[0x600]; // message text built for popups (the account screens use 0x400 and 0x500)
    /* 0x69C */ cUIState* KeyboardPopup; // the keyboard openKeyboard pushed; its events go to onStoredPopupEvent
    /* 0x6A0 */ cScreenPopup* mPopup; // made on first use by createPopup
    /* 0x6A4 */ cUIText* KeyboardTarget; // the text the keyboard types into
    /* 0x6A8 */ int CheckConnection; // checkConnection drops screens while set; cleared by the derived screens' constructors
    /* 0x6AC */ int ConnectionLostShown; // set while the connection-lost popup is up
    /* 0x6B0 */ int Unknown6B0; // set by the login screen before it opens the network settings
    /* 0x6B4 */ int EventPending; // set while an online event waits for canProcessEvents
    /* 0x6B8 */ unsigned short* LockedMessage; // the account-locked popup text (tag "EC_LOCKED"); freed by the destructor
    /* 0x6BC */ int Unknown6BC; // 2 or 0 from the challenge popup's answers
    /* 0x6C0 */ cBXString SelectedPlayer; // setSelectedPlayer / getSelectedPlayer
    /* 0x6C4 */ int PlayerOptionsShown; // set while the player-options popup follows the selection
    /* 0x6C8 */ list<const online::Event*, BXAllocator<online::Event*> > HeldEvents; // events held back (queueEvent)
};

// Stores the front-end path (gFEPath; getFEPath reads it); path 0 also resets the buddy connection.
// descriptive name
void setFEPath(int path);

// An online screen between cFEStateNet and cFEStateNetAccountMem (retail vtable 0x0046B6F8, constructor
// 0x001ABF70; no source name). It shows the "Blank" screen and overrides needsBuddyConnection and updateSkip.
class cFEBlankPopup : public cFEStateNet {
protected:
    cFEBlankPopup() : cFEStateNet(0, 0) {} // for the derived classes whose constructors aren't declared yet

public:
    cFEBlankPopup(cUIEngine* engine, cUIState* parentState);
    virtual ~cFEBlankPopup() {} // inline in retail (copy at 0x001DE918)
    virtual void onCreateScreen();
    virtual bool needsBuddyConnection(); // descriptive name
    virtual void updateSkip();
};

// The net screens' challenge state: one 8-byte object (defined in fe/all_in_one_fe, which zeroes both words), so
// its second word is read and written as a member (descriptive names; the PSP build has no such object).
struct tNetChallengeFlags {
    tNetChallengeFlags() : mPending(0), mNumAIRidersToPreselect(0) {}
    // Cleared by the challenge popup's constructor; nonzero keeps onReturnPopupEvent out of the chat room.
    int mPending;
    // The number of AI riders the challenge popup preselects (set to 4 before it opens).
    int mNumAIRidersToPreselect;
};
extern tNetChallengeFlags gNetChallengePending;


// Out-of-line copies in inline/festatenetbase_1DE7B0 (#pragma implementation).

inline bool cFEStateNet::onInputBegin(cUIInput* input)
{
    return IgnoreInput;
}

inline void cFEStateNet::setupHelp(cUIState* popup)
{
}

inline bool cFEStateNet::needsBuddyConnection()
{
    return true;
}

extern int gFEPath; // the front end path

inline int cFEStateNet::getFEPath()
{
    return gFEPath;
}

inline bool cFEStateNet::fePathIsOnline()
{
    return gFEPath == 1;
}

inline void cFEStateNet::func_001DE890()
{
    Unknown6B0 = 1;
}

inline void cFEStateNet::setPlayerOptionsShown(int value)
{
    PlayerOptionsShown = value;
}

inline int cFEStateNet::canProcessEvents()
{
    int result = 0;
    if (mpScreen != 0) {
        result = GainedFocus != 0;
    }
    return result;
}

inline bool cFEBlankPopup::needsBuddyConnection()
{
    return false;
}

inline void cFEBlankPopup::updateSkip()
{
}

#endif /* FE_FESTATENETBASE_H */
