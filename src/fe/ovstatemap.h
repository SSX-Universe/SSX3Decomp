#ifndef FE_OVSTATEMAP_H
#define FE_OVSTATEMAP_H
#pragma interface

#include "common.h"
#include "be/belibrary.h"
#include "fe/ovstates.h"

enum eMapState {
    kMAPSTATE_SELECTPEAK = 0,
    kMAPSTATE_SELECTGOAL = 1,
    kMAPSTATE_SELECTLOCATION = 2,
};

// Where the map is shown from (PSP values).
enum eMapStyle {
    kMAPSTYLE_FE_SELECTPEAKEVENT = 0,
    kMAPSTYLE_BE_SELECTPEAKEVENT = 1,
    kMAPSTYLE_PAUSE_MAP = 2,
    kMAPSTYLE_TRANSPORT = 3,
    kMAPSTYLE_EOE_TRANSPORT = 4,
};

// Which menu the front-end map starts on (PSP values).
enum eMapFEStartPoint {
    kMAPFESTARTPOINT_PEAK = 0,
    kMAPFESTARTPOINT_LOCATION = 1,
};

// The kinds of event the map can select (PSP values).
enum eMapSelectableEvent {
    kMAPEVENT_RACE = 0,
    kMAPEVENT_FREESTYLE = 1,
    kMAPEVENT_FREERIDE = 2,
    kMAPEVENT_EARNINGS = 3,
};

// One event on the world map (PSP names; PS2 bools are 4 bytes, so size 0x6C).
struct tMapLocation {
    /* 0x00 */ int location; // eBELocationID
    /* 0x04 */ int gameMode; // eBEGameMode
    /* 0x08 */ int gameEvent; // eBEGameEvent
    /* 0x0C */ bool disableInSingleEvent;
    /* 0x10 */ bool useLocationAsLabel;
    /* 0x14 */ char labelName[30];
    /* 0x32 */ char eventDescriptionStr[35];
    /* 0x55 */ char pathName[20];
};

// The map's events for each peak, by game mode (PSP names).
extern const tMapLocation kPeakRaceLocations[3][4];
extern const tMapLocation kPeakFreestyleLocations[3][5];
extern const tMapLocation kPeakFreerideLocations[3][8];

// The peak's index-th event of the selectable event type (eMapSelectableEvent); the first race event for any
// other type (PSP name and signature).
tMapLocation getMapLocationInfo(int peak, int index, int mode);

// The localised name of peak event 6-11 (defined in fe/ovstatepreevent; see docs/unnamed_symbols.md).
unsigned short* getPeakEventName(int event);

// The overlay world map screen. Size 0x124 in the PSP build; only the members and methods used by
// decompiled code are declared. PS2 bools are 4 bytes.
class cUIInput;
class cUIMenu;
class cUIText;
class cUIThing;

class cUITemplate_MAP {
public:
    void onCreateScreen(class cUIScreen* screen, class cUIState* pState);
    void onUpdate();
    void onGainFocus();
    void onDestroyScreen();
    // 1 when the screen should close.
    int onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    // Hides the map as the screen starts to leave (PSP name).
    void setupScreenExit();
    // Takes the peak from the race location unless a peak event is selected (PSP name: the PSP's
    // cOVState_TRANSPORT constructor calls it on its map, as retail's inlined one does).
    void init();
    void setWidgetHiliteColor(cUIText* pText, bool unlocked);
    bool onInputBegin(cUIInput* pInput);
    void onInputAlways(cUIInput* pInput);
    void onWidgetCreate(cUIThing* pWidget);
    void setupPeakInfo();
    void setupPeakGoals();
    // Colours the map's event paths: the one named by `name` (a path, a group of paths or an object on the
    // screen) with the highlight colour, the rest with the dim one.
    void showEventPath(char* pathName);
    void setupPopup();
    void setupLayout();
    int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    bool onGainTransition(bool bFirstTime);
    void setupMenus();
    void setupMenuFocus(eMapState menu);
    void setupLocationInfo();
    void setShowInfo(bool showInfo);
    void setupMapPic();
    void setupEventUnlock();
    void setupPeakUnlock();
    bool isMapEventCompleted(tMapLocation currentLoc, eBEPeakID peakID);
    bool isMapEventLocked(eBEGameEvent gameEvent, eBEPeakID peakID);
    // The localised name of a medal (1 gold, 2 silver, 3 bronze, otherwise platinum).
    unsigned short* getMedalStr(int medal);
    void setWidgetUnHiliteColor(cUIText* pText, bool unlocked);
    static bool isSelectPeakEvent()
    {
        return mMapStyle == kMAPSTYLE_FE_SELECTPEAKEVENT || mMapStyle == kMAPSTYLE_BE_SELECTPEAKEVENT;
    }

    static void setMapStyle(eMapStyle style) { mMapStyle = style; } // PSP name

    static eMapStyle mMapStyle; // gp-0xB5C
    static eMapFEStartPoint mMapFEStart; // gp-0xB58
    static eMapState mMapState; // gp-0xB54
    static eMapSelectableEvent mSelectedEvent; // gp-0xB50
    static int mPeak; // gp-0xB4C

    /* 0x00 */ bool mShowInfo;
    /* 0x04 */ bool mbPeakUnlocked[3];
    /* 0x10 */ bool mbEventUnlocked[4];
    /* 0x020 */ bool mbLocationUnlocked[3][3][8]; // by peak, event type and location
    /* 0x140 */ bool mbLocationEventCompleted[3][3][8];
    /* 0x260 */ tMapLocation mSelectedLocation;
    /* 0x2CC */ bool mTransportPopupActive;
    /* 0x2D0 */ int mPopupType; // 1: the popup only has an OK button
    /* 0x2D4 */ int mMapPicType; // 1: the three peaks; peak + 2: one peak
    /* 0x2D8 */ int mFEAsyncMapFileIndex;
    /* 0x2DC */ bool mMapTextureSet;
    /* 0x2E0 */ float mMapPicAlpha;
    /* 0x2E4 */ class cUIIcon* mpMap;
    /* 0x2E8 */ class cUIScreen* mpScreen; // PSP 0x118
    /* 0x2EC */ class cUIState* mpState;
    /* 0x2F0 */ bool mScreenExiting;
};

// The overlay that shows the world map to travel (PSP name; it holds the map template as its first member).
// Retail vtable 0x004733F8.
class cOVState_TRANSPORT : public cOVState {
public:
    virtual ~cOVState_TRANSPORT();
    cOVState_TRANSPORT() : cOVState(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVState_TRANSPORT(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) { mMap.init(); }
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onGainFocus(cUIState* pPrevState);
    virtual bool onGainTransition(bool bFirstTime);
    virtual bool onInputBegin(cUIInput* pInput);
    virtual void onInputAlways(cUIInput* pInput);
    virtual void onUpdate();
    virtual void onWidgetCreate(cUIThing* pWidget);
    virtual void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    virtual void onMenuGainFocus(cUIGroup* pRootGroup); // empty in retail

    /* 0x9C */ cUITemplate_MAP mMap;
};


// Out-of-line copies in inline/ovstatemap_2211C8 (#pragma implementation).

inline cOVState_TRANSPORT::~cOVState_TRANSPORT()
{
}

inline void cOVState_TRANSPORT::onMenuGainFocus(cUIGroup* pRootGroup)
{
}

#endif /* FE_OVSTATEMAP_H */
