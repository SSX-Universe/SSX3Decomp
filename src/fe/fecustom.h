#ifndef FE_FECUSTOM_H
#define FE_FECUSTOM_H

#pragma interface

#include "ui/uiengine.h"

// The game's implementation of the UI engine hooks (PSP layout). Only the members used by decompiled code
// are declared.
class cUIState;

class cFECustom : public cUICustomInterface {
public:
    cFECustom(); // the default constructor (never called)
    cFECustom(cUIEngine* engine);
    unsigned char getPlayerCtrlMask(char userNum) const;
    void setPlayerCtrlMask(char userNum, unsigned char mask); // PSP name
    void setProfileLaunchScreen(unsigned int s); // PSP name
    // Virtual order from _vt$9cFECustom.
    virtual ~cFECustom();
    virtual void onUpdate();
    virtual bool onScreenEvent(cUIScreen* screen, unsigned int event);
    virtual cUIState* getNextState(cUIState* state, int id);
    virtual cUIState* getPrevState(cUIState* state, int id);

    /* 0x8 */ unsigned char mCtrlMask[2];
    /* 0xC */ int mProfileLaunchScreen; // set to 0x27 before the lodge loads a profile
    // Allocation size is 0x14. The cFEStateTransition the constructor creates (descriptive name).
    /* 0x10 */ cUIState* mpTransition;
};


// Out-of-line copies in inline/fecustom_1DCC60 (#pragma implementation).

inline cFECustom::cFECustom() : cUICustomInterface(0)
{
}

inline cFECustom::~cFECustom()
{
}

inline void cFECustom::onUpdate()
{
}

inline void cFECustom::setProfileLaunchScreen(unsigned int s)
{
    mProfileLaunchScreen = s;
}

#endif /* FE_FECUSTOM_H */
