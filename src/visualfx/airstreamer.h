#ifndef VISUALFX_AIRSTREAMER_H
#define VISUALFX_AIRSTREAMER_H

#include "common.h"
#include "ai/rider.h"

// One segment of an air streamer (PSP name): the streamer's two edge points. 0x20 bytes.
struct tAirStreamerSeg {
    tAirStreamerSeg() {}
    /* 0x00 */ t4Vector l;
    /* 0x10 */ t4Vector r;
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
    /* 0x08 */ int StreamBufHead; // PSP members, at the PSP offset + 4 (the PS2 has the cRider pointer at 0x0)
    /* 0x0C */ int StreamBufLen;
    /* 0x10 */ float mVOffset; // texture scroll
    /* 0x14 */ int mMaxStreamerSegments;
    /* 0x18 */ char Unknown18[0x8];
};

#endif /* VISUALFX_AIRSTREAMER_H */
