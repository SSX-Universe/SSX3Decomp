#ifndef COVSTATE_MAP_H
#define COVSTATE_MAP_H

#include "common.h"
#include "fe/ovstates.h"

class cUIGroup;
class cUIThing;
class cUIMenu;
class cUIText;
class cUIIcon;
class cUIScreen;
class cUIInput;

class cOVState_MAP : public cOVState {
public:
    void onDestroyScreen();
    void setupMapPic();
    void onGainFocus(cUIState* pPrevState);
    void onInputAlways(cUIInput* input);
    void showIndicators();
    void setupScreenExit();
    void cleanupIndicators();
    void setWidgetHiliteColor(cUIText* text, bool hilite);
    void setWidgetUnHiliteColor(cUIText* text, bool hilite);
    void onMenuGainFocus(cUIGroup *);
    void onWidgetCreate(cUIThing *);
    int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);

    /* 0x9C */ char Unknown9C[0x28];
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
};

#endif /* COVSTATE_MAP_H */
