#ifndef VISUALFX_TRICKBOOSTFX_H
#define VISUALFX_TRICKBOOSTFX_H

#include "common.h"
#include "ai/rider.h"

// The blur trails of a trick boost (PSP name; the PSP's cRiderHandler holds two as members, the PS2 derives
// from one). The PSP's members (mPositionBuffer ...) aren't mapped to the PS2 yet.
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __13cTrickBoostFXi builds the cRider at 0x110). 0x110 bytes without cRider.
class cTrickBoostFX : virtual public cRider {
public:
    // Unnamed: what cRiderHandler::resetRiderFX, updateRiderFX, renderRiderFX call (see docs/unnamed_symbols.md).
    void func_002EADC0(); // reset
    void func_002EADD0(); // update
    void func_002EB198(); // render
    /* 0x04 */ char Unknown04[0x10C];
};

#endif /* VISUALFX_TRICKBOOSTFX_H */
