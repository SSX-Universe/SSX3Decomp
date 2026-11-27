#ifndef FE_OVSTATEMAP_H
#define FE_OVSTATEMAP_H

#include "common.h"

enum eMapState {
    kMAPSTATE_SELECTPEAK = 0,
    kMAPSTATE_SELECTGOAL = 1,
    kMAPSTATE_SELECTLOCATION = 2,
};

// The kinds of event the map can select (PSP values).
enum eMapSelectableEvent {
    kMAPEVENT_RACE = 0,
    kMAPEVENT_FREESTYLE = 1,
    kMAPEVENT_FREERIDE = 2,
    kMAPEVENT_EARNINGS = 3,
};

// The overlay world map screen. Size 0x124 in the PSP build; only the members and methods used by
// decompiled code are declared. PS2 bools are 4 bytes.
class cUIInput;
class cUIMenu;
class cUIText;

class cUITemplate_MAP {
public:
    bool onInputBegin(cUIInput* input);
    void onInputAlways(cUIInput* input);
    void setupPeakInfo();
    void setupPeakGoals();
    void setupLayout();
    int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);
    bool onGainTransition(bool gained);
    void setupMenus();
    void setupMenuFocus(eMapState state);
    void setupLocationInfo();
    void setShowInfo(bool show);
    void setupEventUnlock();
    // The localised name of a medal (1 gold, 2 silver, 3 bronze, otherwise platinum).
    unsigned short* getMedalStr(int medal);
    void setWidgetUnHiliteColor(cUIText* text, bool hilite);
    static bool isSelectPeakEvent()
    {
        return mSelectedEvent == kMAPEVENT_RACE || mSelectedEvent == kMAPEVENT_FREESTYLE;
    }

    static eMapState mMapState; // gp-0xB54
    static eMapSelectableEvent mSelectedEvent; // gp-0xB5C

    /* 0x00 */ bool mShowInfo;
    /* 0x04 */ bool mbPeakUnlocked[3];
    /* 0x10 */ bool mbEventUnlocked[4];
    /* 0x020 */ char Unknown020[0x2C8];
    /* 0x2E8 */ class cUIScreen* mpScreen; // PSP 0x118
};

#endif /* FE_OVSTATEMAP_H */
