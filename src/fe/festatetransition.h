#ifndef FE_FESTATETRANSITION_H
#define FE_FESTATETRANSITION_H
#pragma interface

#include "ui/uistate.h"

// Only the parts used by decompiled code are declared.
class cFEStateTransition : public cUIState {
public:
    cFEStateTransition() : cUIState(0) {} // never called; only #pragma implementation emits it
    virtual ~cFEStateTransition();
    // Inline in retail (cFECustom's constructor expands it). Size 0x50.
    cFEStateTransition(cUIEngine* engine) : cUIState(engine)
    {
        mpSnow = 0;
        mpWhite = 0;
    }
    virtual void onCreateScreen();
    virtual bool onScreenEvent(cUIScreen* screen, unsigned int event);
    virtual int handleEvent(int event, void* data);

    /* 0x48 */ cUIScreen* mpSnow;
    /* 0x4C */ cUIScreen* mpWhite;
};


// Out-of-line copies in inline/festatetransition_1DE5F0 (#pragma implementation).

inline cFEStateTransition::~cFEStateTransition()
{
}

#endif /* FE_FESTATETRANSITION_H */
