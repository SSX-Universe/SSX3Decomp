#ifndef VISUALFX_AIRSTREAMER_H
#define VISUALFX_AIRSTREAMER_H

#include "common.h"
#include "ai/rider.h"

// The streamers behind a rider in the air (PSP name; a member pair in the PSP's cRiderHandler, a base on the
// PS2). The PSP's members (StreamBuf, StreamBufHead ...) aren't mapped to the PS2 yet.
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __14cAirStreamerFXi builds the cRider at 0x20). 0x20 bytes without cRider.
class cAirStreamerFX : virtual public cRider {
public:
    // Unnamed: what cRiderHandler::resetRiderFX, updateRiderFX, renderRiderFX call (see docs/unnamed_symbols.md).
    void func_002EF6A0(); // reset
    void func_002EF6D0(); // update
    void func_002EF950(); // render
    /* 0x04 */ char Unknown04[0x1C];
};

#endif /* VISUALFX_AIRSTREAMER_H */
