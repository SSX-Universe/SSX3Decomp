#ifndef FE_FESTATERULESELECT_H
#define FE_FESTATERULESELECT_H
#pragma interface

#include "common.h"
#include "fe/festate.h"
#include "fe/festatenetbase.h"

class cUIMenu;
class cUIGroup;
class cUIListBox;
class cUIScreen;
class cUIPair;

// One player's menu on the bragging rights screen (PSP layout). Size 0x34.
class cBraggingRightsMenu {
public:
    cBraggingRightsMenu();
    // PSP names. setConfirmed also makes the list boxes static.
    void setConfirmed(bool confirmed);
    int findListBoxP(cUIListBox* listBox);
    bool isItemEnable(int item);
    void setEnableFlag(int flag);
    // Recolours the list boxes: the selected row, rows switched on and rows switched off (unnamed).
    void setMenuItemColor();
    cUIListBox* getListBoxP(int row) { return mpListBox[row]; } // PSP name
    bool isConfirmed() const { return mbConfirmed; } // PSP name
    cUIMenu* getMenuP() { return mpPlayerMenu; }     // PSP name
    // Unnamed: hides the rows switched off, on the given screen.
    void setEnableItem(cUIScreen* screen);

    /* 0x00 */ cUIMenu* mpPlayerMenu;
    /* 0x04 */ cUIGroup* mpGroup;
    /* 0x08 */ cUIListBox* mpListBox[8];
    /* 0x28 */ bool mbConfirmed;
    /* 0x2C */ int mcItemEnableFlag;
    // vtable pointer at 0x30
    virtual ~cBraggingRightsMenu();
};

// 1 on the online path (see cFEStateNet::fePathIsOnline).
extern int gFEPath;

// The bragging rights screen. Only what decompiled code uses is declared.
class cFEStateBraggingRights : public cFEStateNet {
public:
    virtual void onMenuGainFocus(cUIGroup* group); // empty in retail
    cFEStateBraggingRights(); // the default constructor (never called)
    cFEStateBraggingRights(cUIEngine* engine);
    virtual ~cFEStateBraggingRights();
    virtual void onGainFocus(cUIState* state);
    virtual bool onGainTransition(bool gained);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual void onRender2D();
    virtual void onPopupEvent(cUIState* state, unsigned int event);
    virtual int handleEvent(int event, void* data);
    // Unnamed (see docs/unnamed_symbols.md): handles the events of popup 0x838 on the online path.
    void onOnlineAbortPopupEvent(cUIState* state, unsigned int event);

    virtual void onWidgetCreate(cUIThing* widget);
    // The help popup's lines (the base's unnamed slot).
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onNetEvent(int event, void* data); // descriptive name

    // Unnamed: set and read one of a player's options on the screen; rows 0-2 and 7 belong to the other player.
    void updateBE(int player, int option, int value);
    int getBEData(int player, int option);
    // Shows the prompt that fits who has confirmed (unnamed).
    void updateConfirmedState();

    /* 0x6D0 */ cBraggingRightsMenu mMenuCtrl[2]; // PSP 0x48
    /* 0x738 */ signed char* mpGameEventMapping; // PSP name: the option each row shows, -1 for none
};

// The data of the bragging rights screen's online events (no source name).
struct tUnknownBraggingEvent {
    /* 0x00 */ char Unknown00[0x8]; // online::Event
    /* 0x08 */ int mPlayer;
    /* 0x0C */ int mRow;
    /* 0x10 */ void* mData;
};

// The rule selection screen (PSP and July 17 class name). Only what decompiled code uses is declared.
class cFEStateRuleSelect : public cFEState {
public:
    cFEStateRuleSelect() {} // never called; only #pragma implementation emits it
    cFEStateRuleSelect(cUIEngine* engine);
    virtual ~cFEStateRuleSelect();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
    virtual int onWidgetPair(cUIPair* pair, unsigned int message);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);

    // Fills the visible rows from the rule at first (PSP name).
    void setupMenu(signed char first);

    // PSP names (declared in the PSP debug info; their signatures are from the PS2 code).
    void updateBE(int rule, int value); // stores a rule's setting in cBERules::mRules
    int getBEData(int rule);            // reads it back, -1 for an unknown rule
    void checkConflictForMenu(cUIListBox* listBox);
    void updateMenuColor();

    /* 0x48 */ signed char* mpGameEventMapping; // the rule each row shows
    /* 0x4C */ int mCurrentMenuEnableState;
    /* 0x50 */ char mcArraySize;
    /* 0x51 */ char mcRuleConflictRefTable[15];
    /* 0x60 */ cUIPair* mpMenuItemTable[15]; // PSP name; size 0x9C
};

// The rows' rules for each game event (unnamed tables).
extern signed char kRaceRuleRows[16];
extern signed char kSlopestyleRuleRows[16];
extern signed char kRivalTimeRuleRows[16];
extern signed char kBigAirRuleRows[8];
extern signed char kSuperpipeRuleRows[8];
extern signed char kRivalPointsRuleRows[8];

// The options each bragging rights game event shows, and each option's title string name (unnamed tables).
extern signed char kRaceBraggingOptions[8];
extern signed char kSlopestyleBraggingOptions[8];
extern signed char kBigAirBraggingOptions[8];
extern signed char kSuperpipeBraggingOptions[8];
extern signed char kRivalTimeBraggingOptions[8];
extern signed char kRivalPointsBraggingOptions[8];
extern const char* kBraggingRightsTitleStrings[];

// Each rule's list type (1-6) and title string name (unnamed tables).
extern signed char kRuleListTypes[16];
extern const char* kRuleTitleStrings[16];

// Each rule's help string name (unnamed table).
extern const char* kRuleHelpStrings[];

// For each rule, the rules that can stay on beside it (bit n - 1 is rule n; unnamed table).
extern int kRuleCompatibility[15];


// Out-of-line copies in inline/festateruleselect_1DF3E0 (#pragma implementation).

inline cFEStateRuleSelect::~cFEStateRuleSelect()
{
}

inline cBraggingRightsMenu::~cBraggingRightsMenu()
{
}


inline cFEStateBraggingRights::cFEStateBraggingRights() : cFEStateNet(0, 0)
{
}

inline cFEStateBraggingRights::~cFEStateBraggingRights()
{
}

inline void cFEStateBraggingRights::onMenuGainFocus(cUIGroup* group)
{
}

#endif /* FE_FESTATERULESELECT_H */
