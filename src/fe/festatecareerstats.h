#ifndef FE_FESTATECAREERSTATS_H
#define FE_FESTATECAREERSTATS_H
#pragma interface

#include "common.h"
#include "fe/festate.h"

// The career statistics screen (retail vtable slot 4 is onCreateScreen). PSP names.
class cUIMenu;
class cUIThing;
class cUIEngine;
class cUIInput;

class cFEStateCareerStats : public cFEState {
public:
    cFEStateCareerStats() {} // never called; only #pragma implementation emits it
    cFEStateCareerStats(cUIEngine* engine);
    virtual ~cFEStateCareerStats();
    virtual bool onGainTransition(bool firstTime);
    virtual void onGainFocus(cUIState* previous);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onCreateScreen();
    virtual bool onInputBegin(cUIInput* input);
    // Unnamed; see docs/unnamed_symbols.md. onCreateScreen calls them after clearing the statistics.
    void initTotalEventMedal();
    void setupLayout();
    // Focuses the list for a statistics page (0 highlights, 1 races, 2 freestyle, 3 rider's best) and fills it.
    void setupMenuFocus(int statsState);
    void setupHighlightsList();
    void setupRidersBest();
    // Unnamed list setups for pages 1 and 2; see docs/unnamed_symbols.md.
    void setupRacePlatinumMedalsList();
    void setupFSPlatinumMedalsList();
    void setTextSafe(const char* name, const char* text); // sets a text widget (unnamed)
    int getOwnedMedalByith(unsigned int bits, int n, int count); // index of the nth set bit (unnamed)

    /* 0x48 */ int mStatsState;
    /* 0x4C */ int mTopHighlightNumber;
    /* 0x50 */ int mTopRaceEvent;
    /* 0x54 */ int mTopFreestyleEvent;
    /* 0x58 */ int mTotalRaceEvent;
    /* 0x5C */ int mTotalOwnedRaceEvent;
    /* 0x60 */ unsigned int mbitOwnedRaceMedal;
    /* 0x64 */ unsigned int mbitOpenedRace;
    /* 0x68 */ int mTotalFreestyleEvent;
    /* 0x6C */ int mTotalOwnedFSEvent;
    /* 0x70 */ unsigned int mbitOwnedFSMedal;
    /* 0x74 */ unsigned int mbitOpenedFS;
};


// Out-of-line copies in inline/festatecareerstats_220E58 (#pragma implementation).

inline cFEStateCareerStats::~cFEStateCareerStats()
{
}

#endif /* FE_FESTATECAREERSTATS_H */
