#ifndef FE_FESTATENETMAINMENU_H
#define FE_FESTATENETMAINMENU_H

#pragma interface

#include "common.h"
#include "fe/festatenetbase.h"

// The online main menu and the screens it opens. The class names are the July 17 prototype's (its vtables and
// inline functions) and retail's allocation tags; each override is named by its slot in the retail vtable.
// cFEStateNetQuickMessages is retail-only. Only the members decompiled code uses are declared.

// The online main menu (allocation tag "cFEStateOnlineMainMenu", 0x6D0 bytes: the base's size). Its constructor
// and vtable are emitted in fe/festatenetcreate.
class cFEStateOnlineMainMenu : public cFEStateNet {
public:
    cFEStateOnlineMainMenu(); // the default constructor (never called)
    virtual ~cFEStateOnlineMainMenu();
    cFEStateOnlineMainMenu(cUIEngine* engine);
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual int onNetEvent(int event, void* data); // descriptive name

    // Popup handlers (unnamed): 0x82D and 0x846.
    void onQuitOnlinePopupEvent(cUIState* popup, unsigned int event);
    void func_001C0218(cUIState* popup, unsigned int event); // only forwards other events; nothing calls it
    void onLogoutPopupEvent(cUIState* popup, unsigned int event);
};

// The user agreement ("cFEStateOnlineAgreement", 0x6DC bytes). Retail vtable 0x0046AC38.
class cFEStateOnlineAgreement : public cFEStateNet {
public:
    cFEStateOnlineAgreement();
    cFEStateOnlineAgreement(cUIEngine* engine);
    cFEStateOnlineAgreement(cUIEngine* engine, cUIState* parent);
    virtual ~cFEStateOnlineAgreement();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual bool onLoseTransition(); // inline in July 17 (copy at 0x001DF630)
    virtual void onUpdate();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual int onNetEvent(int event, void* data); // descriptive name

    void fillAgreementText(); // loads the agreement text (unnamed)

    /* 0x6D0 */ unsigned int* mpStringIDs; // the agreement's string IDs (new[]), freed by the destructor; descriptive name
    /* 0x6D4 */ unsigned int mNumStrings; // how many; descriptive name
    /* 0x6D8 */ unsigned int mNumShown; // how many onUpdate has added to the scroll text; descriptive name
};

// The quick play options popup ("cFEStateNetQuickPlayPopup", 0x734 bytes). Retail vtable 0x0046AB28.
class cFEStateNetQuickPlayPopup : public cFEStateNet {
public:
    cFEStateNetQuickPlayPopup(); // the default constructor (never called)
    cFEStateNetQuickPlayPopup(cUIEngine* engine, cUIState* parent);
    virtual ~cFEStateNetQuickPlayPopup(); // inline (copy at 0x001DF678)
    virtual void onCreateScreen();
    virtual bool onLoseTransition(); // inline in July 17 (copy at 0x001DF6A0)
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual int onWidgetPair(cUIPair* pair, unsigned int event);
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual int onNetEvent(int event, void* data); // descriptive name

    void onOptionsPopupEvent(cUIState* popup, unsigned int event); // handles popup 0x82F (unnamed)
    void showOptions(bool visible); // shows or hides the options text and its button icon (unnamed)
    void lockOptions(bool isStatic); // sets the static flag of the 15 widgets (unnamed)

    /* 0x6D0 */ void* mpPicked[5]; // the entry data picked in each of the five list boxes, handed to the lobby manager; descriptive name
    /* 0x6E4 */ cUIThing* Unknown6E4; // hidden when popup 0x82F closes
    /* 0x6E8 */ int mCountdown; // counts down; reset to 30; descriptive name
    /* 0x6EC */ bool mCountingDown; // while set, onUpdate counts mCountdown down; descriptive name
    /* 0x6F0 */ int Unknown6F0;
    /* 0x6F4 */ cUIText* mpButtonText; // the button text (kT_BTNOK); descriptive name
    /* 0x6F8 */ cUIThing* mpOptionWidgets[10]; // [0-4] the static texts, [5-9] the list boxes (ranked, race, big air, superpipe, slopestyle); descriptive name
    /* 0x720 */ cUIThing* mpPairs[5]; // the pairs; descriptive name
};

// "cFEStateNetSSXWorld", 0x6D0 bytes (no members of its own). Retail vtable 0x0046AA18.
class cFEStateNetSSXWorld : public cFEStateNet {
public:
    cFEStateNetSSXWorld(); // the default constructor (never called)
    cFEStateNetSSXWorld(cUIEngine* engine);
    virtual ~cFEStateNetSSXWorld(); // inline (copy at 0x001DF6E8)
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void setupHelp(cUIState* popup); // descriptive name
};

// The quick messages screen ("cFEStateNetQuickMessages", 0x6FC bytes; not in the July 17 prototype). Retail vtable
// 0x0046A908.
class cFEStateNetQuickMessages : public cFEStateNet {
public:
    cFEStateNetQuickMessages(); // the default constructor (never called)
    cFEStateNetQuickMessages(cUIEngine* engine);
    virtual ~cFEStateNetQuickMessages(); // inline (copy at 0x001DF750)
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual void onUpdate();
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void setupHelp(cUIState* popup); // descriptive name

    void fillMessages(); // unnamed; calls fillMessage for the ten messages
    // Popup handlers (unnamed): 0x83A and 0x83B.
    void onSaveQuickMessagePopupEvent(cUIState* popup, unsigned int event); // descriptive name
    void onResetKeysPopupEvent(cUIState* popup, unsigned int event);
    void fillMessage(int index); // unnamed; shows the index+1 label and the message text
    void onKeyboardDone(); // unnamed; stores the text the keyboard popup returned for message KeyboardPopup->miMiscData
    void setClippedText(cUIText* text, const char* string); // unnamed
    int func_001DF778() { return Unknown6D0; }              // unnamed

    /* 0x6D0 */ int Unknown6D0;
    /* 0x6D4 */ cUIText* mpMessageTexts[10]; // the ten message widgets; descriptive name
};

// One row of the stats screen's course table (retail .rodata at 0x0046D9B8, 0x1D rows of 0x10 bytes).
struct tStatsCourse {
    /* 0x0 */ int Id;
    /* 0x4 */ int Location; // for getLocationName
    /* 0x8 */ int Event; // matches the entry data of the event list
    /* 0xC */ int Mode; // matches cFEStateStats::Unknown6E0
};
// The three tables are defined in fe/all_in_one_fe (the end of the first front-end unity unit's .rodata).
extern const tStatsCourse kStatsCourses[0x1D]; // descriptive name
extern const int kStatsFreestyleModes[4]; // descriptive name: the event modes listed for Unknown6E0 == 2 (4 is the "back country" entry)
extern const int kStatsRaceModes[4]; // descriptive name: and for Unknown6E0 == 1

// The player stats screen ("cFEStateStats", 0x6F0 bytes). Retail vtable 0x00468278.
class cFEStateStats : public cFEStateNet {
public:
    cFEStateStats();
    cFEStateStats(cUIEngine* engine);
    virtual ~cFEStateStats(); // inline (copy at 0x001E0E98)
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual void onInputAlways(cUIInput* input);
    virtual void onUpdate();
    virtual void onMenuGainFocus(cUIGroup* group); // empty; inline in July 17 (copy at 0x001E0EC0)
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual int onNetEvent(int event, void* data); // descriptive name
    virtual void updateSkip();

    void fillResultsRows(); // unnamed; onWidgetMenu calls it on event 4
    void setMode(int mode); // switches the results screen to a mode: 0 overall, 1 race, 2 freestyle (unnamed)
    void requestStats(int unknown); // unnamed
    void setSlider(int index, int count); // places the slider along its box for entry index of count (unnamed)
    void showEventMenu(bool visible); // shows or hides the event and course widgets (unnamed)
    void fillEventList(); // refills the event list for the mode in Unknown6E0 (unnamed)
    void fillCourseList(); // refills the course list for the selected event (unnamed)
    void scrollDown(); // scrolls down (unnamed)
    // Writes a time given in frames as "mm:ss.xx", or "hh:mm:ss.xx" from an hour up (unnamed).
    void formatTime(char* buffer, int frames); // descriptive name
    void scrollUp(); // scrolls up (unnamed)

    /* 0x6D0 */ cUIMenu* mpMenus[4]; // [3] is the menu onNetEvent resets; descriptive name
    /* 0x6E0 */ int Unknown6E0;
    /* 0x6E4 */ unsigned int Unknown6E4; // below 3, up and down scroll the scores
    /* 0x6E8 */ int mMenuItem; // the menu item onWidgetMenu was given; descriptive name
    /* 0x6EC */ int Unknown6EC;
};

// The online news ("cFEStateNetNews", 0x6D0 bytes). Retail vtable 0x00468168.
class cFEStateNetNews : public cFEStateNet {
public:
    cFEStateNetNews();
    cFEStateNetNews(cUIEngine* engine);
    virtual ~cFEStateNetNews(); // inline (copy at 0x001E0EC8)
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool firstTime);
    virtual bool onLoseTransition(); // copy at 0x001E0EF0
    virtual void onUpdate();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual void setupHelp(cUIState* popup); // descriptive name
    virtual int onNetEvent(int event, void* data); // descriptive name
    virtual void updateSkip();
};


// Out-of-line copies in inline/festatenetmainmenu_1DF5C8 (#pragma implementation).

inline cFEStateOnlineMainMenu::cFEStateOnlineMainMenu() : cFEStateNet(0, 0)
{
}

inline cFEStateOnlineMainMenu::~cFEStateOnlineMainMenu()
{
}

inline bool cFEStateOnlineAgreement::onLoseTransition() {
    return true;
}

inline cFEStateNetQuickPlayPopup::cFEStateNetQuickPlayPopup() : cFEStateNet(0, 0)
{
    mCountingDown = false;
}

inline cFEStateNetQuickPlayPopup::~cFEStateNetQuickPlayPopup()
{
}

inline bool cFEStateNetQuickPlayPopup::onLoseTransition()
{
    return true;
}

inline cFEStateNetSSXWorld::cFEStateNetSSXWorld() : cFEStateNet(0, 0)
{
}

inline cFEStateNetSSXWorld::~cFEStateNetSSXWorld()
{
}

inline cFEStateNetQuickMessages::cFEStateNetQuickMessages() : cFEStateNet(0, 0)
{
}

inline cFEStateNetQuickMessages::~cFEStateNetQuickMessages()
{
}


// Out-of-line copies in inline/festatenetmainmenu_1E0E98 (#pragma implementation).

inline cFEStateStats::~cFEStateStats()
{
}

inline void cFEStateStats::onMenuGainFocus(cUIGroup* group) {}

inline cFEStateNetNews::~cFEStateNetNews()
{
}

inline bool cFEStateNetNews::onLoseTransition()
{
    return true;
}

#endif /* FE_FESTATENETMAINMENU_H */
