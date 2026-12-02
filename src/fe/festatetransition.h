#ifndef FE_FESTATETRANSITION_H
#define FE_FESTATETRANSITION_H

#include "ui/uistate.h"

// Only the parts used by decompiled code are declared.
class cFEStateTransition : public cUIState {
public:
    virtual void onCreateScreen();
    virtual bool onScreenEvent(cUIScreen* screen, unsigned int event);
    virtual int handleEvent(int event, void* data);

    /* 0x48 */ cUIScreen* mpSnow;
    /* 0x4C */ cUIScreen* mpWhite;
};

#endif /* FE_FESTATETRANSITION_H */
