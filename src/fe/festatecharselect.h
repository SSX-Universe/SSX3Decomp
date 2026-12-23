#ifndef FE_FESTATECHARSELECT_H
#define FE_FESTATECHARSELECT_H

#pragma interface

#include "common.h"
#include "fe/festate.h"
#include "vector.h"

// The character select screen. Only the methods used by decompiled code are declared.
class cFEStateCharSelect : public cFEState {
public:
    cFEStateCharSelect(cUIEngine* engine, char userNum);
    virtual ~cFEStateCharSelect();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onGainFocus(cUIState* state);
    virtual bool onGainTransition(bool gaining);
    virtual bool onInputBegin(cUIInput* input);
    virtual void onUpdate();
    virtual void onRender2D();
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);

    // PSP names, by method order; both are in fe/festatecharsetup's range.
    void updateWidget(char userNum, char charID);
    void updateCharacter3DPos();

    /* 0x48 */ cUIThing* mpSelectedCharWidget; // PSP names
    /* 0x4C */ int mCheatCharID;
    /* 0x50 */ int mSaveCurrentCtrl;
    /* 0x54 */ bool mbIsFirst;
    /* 0x58 */ float mZoom;
    /* 0x5C */ float mPan;
    /* 0x60 */ float mPlayerRotation;
    /* 0x70 */ t4Vector mCharPos;
    /* 0x80 */ bool mbDraw3D;
};


// Out-of-line copies in inline/festatecharselect_1DD840 (#pragma implementation).

inline cFEStateCharSelect::~cFEStateCharSelect()
{
}

// The character at each place in the names menu (fe/festatecharselect; see docs/unnamed_symbols.md).
extern char kCharSelectOrder[10];

#endif /* FE_FESTATECHARSELECT_H */
