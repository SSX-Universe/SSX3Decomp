#ifndef VISUALFX_AIRSTREAMER_H
#define VISUALFX_AIRSTREAMER_H

#include "common.h"
#include "ai/rider.h"

// One segment of an air streamer (PSP name). 0x20 bytes; its members aren't laid out yet.
struct tAirStreamerSeg {
    tAirStreamerSeg() {}
    /* 0x00 */ char Unknown00[0x20];
};

// The streamers behind a rider in the air (PSP name; a member pair in the PSP's cRiderHandler, a base on the
// PS2). Of the PSP's members only StreamBuf is mapped to the PS2 so far.
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __14cAirStreamerFXi builds the cRider at 0x20). 0x20 bytes without cRider.
class cAirStreamerFX : virtual public cRider {
public:
    // PSP names.
    cAirStreamerFX();
    ~cAirStreamerFX();
    // Unnamed: what cRiderHandler::resetRiderFX, updateRiderFX, renderRiderFX call (see docs/unnamed_symbols.md).
    void func_002EF6A0(); // reset
    void func_002EF6D0(); // update
    void func_002EF950(); // render
    /* 0x04 */ tAirStreamerSeg* StreamBuf;
    /* 0x08 */ char Unknown08[0x18];
};

#endif /* VISUALFX_AIRSTREAMER_H */
