#ifndef FE_OVSTATEMAPCLASS_H
#define FE_OVSTATEMAPCLASS_H
#pragma interface

#include "common.h"
#include "fe/ovstates.h"
#include "vector.h"

class cUIGroup;
class cUIThing;
class cUIMenu;
class cUIText;
class cUIIcon;
class cUIScreen;
class cUIInput;

class cOVState_MAP : public cOVState {
public:
    cOVState_MAP() : cOVState(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVState_MAP(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    virtual ~cOVState_MAP();
    virtual void onUpdate();
    void onCreateScreen();
    void onDestroyScreen();
    void setupPopup();
    void setupPlayerIndicator();
    void setupLocalSessionList();
    void setupMapPic();
    void onGainFocus(cUIState* pPrevState);
    bool onGainTransition(bool gained);
    void onInputAlways(cUIInput* input);
    void showIndicators();
    void setupScreenExit();
    void cleanupIndicators();
    void hideIndicators();
    void setWidgetHiliteColor(cUIText* text, bool hilite);
    void setWidgetUnHiliteColor(cUIText* text, bool hilite);
    void onMenuGainFocus(cUIGroup *);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    void onWidgetCreate(cUIThing *);
    int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);

    /* 0x9C */ bool mbSessionUnlocked[8];   // PSP 0x90
    /* 0xBC */ bool mSessionPopupActive;    // PSP 0x98
    /* 0xC0 */ int mSessionPointsOnPic;     // PSP 0x9C
    /* 0xC4 */ int mFEAsyncMapFileIndex; // PSP 0xA0
    /* 0xC8 */ bool mMapTextureSet;
    /* 0xCC */ float mMapPicAlpha;
    /* 0xD0 */ cUIIcon* mpMap;
    /* 0xD4 */ cUIScreen* mpScreen;
    /* 0xD8 */ int mSelectedSessionPoint;
    /* 0xDC */ bool mScreenExiting;
    /* 0xE0 */ cUIIcon* mpPlayerIcon;
    /* 0xE4 */ cUIIcon* mpSessionIcons[8];       // PSP 0xC0
    /* 0x104 */ cUIIcon* mpSessionHighlights[8]; // PSP 0xE0
    /* 0x124 */ t3Vector mHighlightOriginalPos[8];
    /* 0x184 */ cUIIcon* mpChallengeIcons[8];
    /* 0x1A4 */ cUIIcon* mpChallengeHighlights[8];
    /* 0x1C4 */ float mHighlightAlpha;
    /* 0x1C8 */ float mHighlightDiff;
    /* 0x1CC */ float mIndicatorSize;
    /* 0x1D0 */ float mIndicatorSizeDiff;
};


// Out-of-line copies in inline/ovstatemapclass_2212C8 (#pragma implementation).

inline cOVState_MAP::~cOVState_MAP()
{
}

inline void cOVState_MAP::onMenuGainFocus(cUIGroup *) {}

#endif /* FE_OVSTATEMAPCLASS_H */
