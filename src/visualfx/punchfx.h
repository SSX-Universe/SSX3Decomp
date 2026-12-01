#ifndef VISUALFX_PUNCHFX_H
#define VISUALFX_PUNCHFX_H

#include "common.h"
#include "ai/rider.h"

// The punch impact sprites (PSP name). The PSP's members (mSprites, mActive) aren't mapped to the PS2 yet.
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __8cPunchFXi builds the cRider at 0xB0). 0xB0 bytes without cRider.
class cPunchFX : virtual public cRider {
public:
    void update();
    // Unnamed: what cRiderHandler::resetRiderFX, renderRiderFX call (see docs/unnamed_symbols.md).
    void func_002F1148(); // reset
    void func_002F1510(); // render
    /* 0x04 */ char Unknown04[0xAC];
};

#endif /* VISUALFX_PUNCHFX_H */
