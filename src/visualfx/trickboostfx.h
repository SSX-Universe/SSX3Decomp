#ifndef VISUALFX_TRICKBOOSTFX_H
#define VISUALFX_TRICKBOOSTFX_H

#include "common.h"
#include "ai/rider.h"

// The blur trails of a trick boost (PSP name; the PSP's cRiderHandler holds two as members, the PS2 derives
// from one). Only mPositionBuffer of the PSP's members is mapped to the PS2 so far.
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __13cTrickBoostFXi builds the cRider at 0x110). 0x110 bytes without cRider.
class cTrickBoostFX : virtual public cRider {
public:
    // PSP names.
    cTrickBoostFX();
    ~cTrickBoostFX();
    // Unnamed: what cRiderHandler::resetRiderFX, updateRiderFX, renderRiderFX call (see docs/unnamed_symbols.md).
    void func_002EADC0(); // reset
    void func_002EADD0(); // update
    void func_002EB198(); // render
    /* 0x004 */ char Unknown04[0x1C];
    // The nested empty array ctor loop in the ctor (3 x 4). The PSP's mPositionBuffer is [4][3]; the name is
    // carried over, the other PSP members below aren't mapped yet.
    /* 0x020 */ t4Vector mPositionBuffer[3][4];
    /* 0x0E0 */ char UnknownE0[0x30];
};

#endif /* VISUALFX_TRICKBOOSTFX_H */
