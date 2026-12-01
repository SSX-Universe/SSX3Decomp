#ifndef VISUALFX_PLAYERINDICATORFX_H
#define VISUALFX_PLAYERINDICATORFX_H

#include "common.h"
#include "ai/rider.h"

// The pulsing indicator over a player (PSP name). The PSP's members (PulseAng, MinColor, MaxColor,
// CurColor) aren't mapped to the PS2 yet.
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __18cPlayerIndicatorFXi builds the cRider at 0x40). 0x40 bytes without cRider.
class cPlayerIndicatorFX : virtual public cRider {
public:
    // PSP names.
    cPlayerIndicatorFX();
    ~cPlayerIndicatorFX();
    // Unnamed: what cRiderHandler::resetRiderFX, updateRiderFX, renderRiderFX call (see docs/unnamed_symbols.md).
    void func_002E3930(); // reset
    void func_002E39D8(); // update
    void func_002E3AF8(); // render
    /* 0x04 */ char Unknown04[0x3C];
};

#endif /* VISUALFX_PLAYERINDICATORFX_H */
