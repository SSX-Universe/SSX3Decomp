#ifndef INPUT_PADCACHE_H
#define INPUT_PADCACHE_H

#include "common.h"

// One game pad. Only what decompiled code uses is declared.
class cPadDevice {
public:
    virtual ~cPadDevice();
    // Fills buttons with up to maxButtons values and returns how many.
    virtual int sampleButtons(float* buttons, int maxButtons);
    virtual int numActuators();
    virtual void setActuator(int actuator, float strength);
    void clearAllVibrations();
};

// Creates up to maxDevices (at most 2) cPS2PadDevices ("PS2Pad" allocations) into devices and returns how many
// (input/ps2pad). Unnamed (see docs/unnamed_symbols.md).
int func_00326D60(cPadDevice** devices, int maxDevices);

// One pad's buttons for one frame (PSP name). Size 0x64.
struct CacheLine {
    /* 0x00 */ int NumButtons;
    /* 0x04 */ float Buttons[24];
};

// Buffers pad input between frames. Only the members used by decompiled code are declared.
class cPadCache {
public:
    int flush() const;
    bool nextInput();
    int numButtons(int pad) const;
    void init();
    const float* buttonValues(int pad) const;
    int numPads() const { return NumPadDevices; }
    void clearAllVibrations();
    void purge();

    void cacheInput();

    /* 0x0000 */ CacheLine InputCache[30][4]; // [frame][pad]
    /* 0x2EE0 */ mutable int CacheReadPos;
    /* 0x2EE4 */ volatile int CacheWritePos;
    /* 0x2EE8 */ int NumPadDevices;
    /* 0x2EEC */ cPadDevice* PadDevices[4]; // init fills up to 4 (1 in the PSP build); size 0x2EFC
};

// The game's pad cache (small data).
extern cPadCache* PadCache;

#endif /* INPUT_PADCACHE_H */
