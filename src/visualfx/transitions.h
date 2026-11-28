#ifndef VISUALFX_TRANSITIONS_H
#define VISUALFX_TRANSITIONS_H

#pragma interface

#include "common.h"
#include "argb.h"
#include "visualfx/transitionman.h"

// A screen fade in one colour. Only the members used by decompiled code are declared.
class cFade_TObj : public cTransitionObj {
public:
    cFade_TObj(tARGB colour)
        : mColour(colour)
    {
    }
    virtual ~cFade_TObj();

    /* 0x4 */ tARGB mColour; // PSP 0x10
};

#endif /* VISUALFX_TRANSITIONS_H */
