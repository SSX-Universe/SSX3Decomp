#ifndef VISUALFX_DYNAMICSPRAYFX_H
#define VISUALFX_DYNAMICSPRAYFX_H

#include "common.h"
#include "ai/rider.h"

// The snow spray particle profiles (July 17 name, from dynamicsprayfx.cpp and _vt$15cDynamicSprayFX$6cRider;
// not in the PSP build). Its ctor fills ten emitter profiles; the members aren't mapped yet.
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __15cDynamicSprayFXi builds the cRider at 0x130). 0x130 bytes without cRider.
class cDynamicSprayFX : virtual public cRider {
public:
    // Unnamed: what cRiderHandler::resetRiderFX, updateRiderFX, renderRiderFX call (see docs/unnamed_symbols.md).
    void func_002DF3B0(); // reset
    void func_002DF920(); // update
    void func_002E24D0(); // render
    // Unnamed: takes a landing (see docs/unnamed_symbols.md).
    void func_002E23E0(const t4Vector& pos, const t4Vector& normal, int surface, float speed, int unknown);
    /* 0x04 */ char Unknown04[0x12C];
};

#endif /* VISUALFX_DYNAMICSPRAYFX_H */
