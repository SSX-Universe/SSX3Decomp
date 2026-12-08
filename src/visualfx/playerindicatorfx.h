#ifndef VISUALFX_PLAYERINDICATORFX_H
#define VISUALFX_PLAYERINDICATORFX_H

#pragma interface

#include "common.h"
#include "ai/rider.h"
#include "argb.h"
class cReplayFramePtr;

// The pulsing indicator over a player (PSP name). The PSP's members (PulseAng, MinColor, MaxColor,
// CurColor) aren't mapped to the PS2 yet.
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __18cPlayerIndicatorFXi builds the cRider at 0x40). 0x40 bytes without cRider.
class cPlayerIndicatorFX : virtual public cRider {
public:
    // PSP names.
    cPlayerIndicatorFX();
    ~cPlayerIndicatorFX();
    // PSP names, by their place after the destructor and their callers (cRiderHandler::resetRiderFX,
    // updateRiderFX, renderRiderFX). The PSP versions take the rider; the PS2 uses its cRider base.
    void reset();
    // July 17 names (.gnu.linkonce.t); nothing calls them in retail.
    void writeToReplayFrame(cReplayFramePtr* frame) {}
    void readFromReplayFrame(cReplayFramePtr* frame) { reset(); }
    void update();
    void render();
    /* 0x04 */ float PulseAng;
    /* 0x08 */ tARGB MinColor;
    /* 0x18 */ tARGB MaxColor;
    /* 0x28 */ tARGB CurColor;
    /* 0x38 */ char Unknown38[0x8];
};

#endif /* VISUALFX_PLAYERINDICATORFX_H */
