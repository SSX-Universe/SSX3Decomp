#ifndef VISUALFX_PUNCHFX_H
#define VISUALFX_PUNCHFX_H

#pragma interface

#include "common.h"
#include "ai/rider.h"
class cReplayFramePtr;

// One impact sprite's colour: four floats (no source name). The empty constructor keeps retail's array
// constructor loop.
struct tUnknownPunchColor {
    tUnknownPunchColor() {}
    tUnknownPunchColor(float first, float rest)
    {
        Unknown0 = first;
        Unknown4 = rest;
        Unknown8 = rest;
        UnknownC = rest;
    }

    /* 0x0 */ float Unknown0;
    /* 0x4 */ float Unknown4;
    /* 0x8 */ float Unknown8;
    /* 0xC */ float UnknownC;
};

// The punch impact sprites (PSP name). The PSP's mActive is at 0xA0; its mSprites are three arrays on the PS2.
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __8cPunchFXi builds the cRider at 0xB0). 0xB0 bytes without cRider.
class cPunchFX : virtual public cRider {
public:
    cPunchFX();
    ~cPunchFX();
    void update();
    // What cRiderHandler::resetRiderFX and renderRiderFX call.
    void reset(); // PSP name
    // July 17 names (.gnu.linkonce.t); nothing calls them in retail.
    void writeToReplayFrame(cReplayFramePtr* frame) {}
    void readFromReplayFrame(cReplayFramePtr* frame) { reset(); }
    void render(); // PSP name; placed by the PSP method order (ctor, dtor, reset, update, render)
    /* 0x10 */ t4Vector Unknown10[4];           // sprite positions
    /* 0x50 */ tUnknownPunchColor Unknown50[4]; // sprite colours
    /* 0x90 */ float Unknown90[4];              // sprite sizes
    /* 0xA0 */ int mActive;
};

#endif /* VISUALFX_PUNCHFX_H */
