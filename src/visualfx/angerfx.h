#ifndef VISUALFX_ANGERFX_H
#define VISUALFX_ANGERFX_H

#include "common.h"
#include "ai/rider.h"

// One of the two 0x2C-byte records the anger effect allocates. No source name.
struct tUnknownAngerStreamer {
    tUnknownAngerStreamer() {}
    /* 0x00 */ char Unknown00[0x2C];
};

// The anger effect (July 17 name, from angerfx.cpp and _vt$8cAngerFX$6cRider; not in the PSP build).
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __8cAngerFXi builds the cRider at 0x10). 0x10 bytes without cRider.
class cAngerFX : virtual public cRider {
public:
    cAngerFX();
    ~cAngerFX();
    // Unnamed: what cRiderHandler::resetRiderFX, updateRiderFX, renderRiderFX call (see docs/unnamed_symbols.md).
    void func_002D4BE0(); // reset
    void func_002D4C08(); // update
    void func_002D5048(); // render
    /* 0x04 */ tUnknownAngerStreamer* Unknown04;
    /* 0x08 */ char Unknown08[0x8];
};

#endif /* VISUALFX_ANGERFX_H */
