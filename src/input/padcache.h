#ifndef INPUT_PADCACHE_H
#define INPUT_PADCACHE_H

#include "common.h"

// One game pad. Only what decompiled code uses is declared.
class cPadDevice {
public:
    virtual ~cPadDevice();
    void clearAllVibrations();
};

// Buffers pad input between frames. Only the members used by decompiled code are declared.
class cPadCache {
public:
    int flush() const;
    bool nextInput();
    int numButtons(int pad) const;
    const float* buttonValues(int pad) const;
    int numPads() const { return NumPadDevices; }
    void clearAllVibrations();
    void purge();

    /* 0x0000 */ char Unknown0000[0x2EE0];
    /* 0x2EE0 */ mutable int CacheReadPos;
    /* 0x2EE4 */ volatile int CacheWritePos;
    /* 0x2EE8 */ int NumPadDevices;
    /* 0x2EEC */ cPadDevice* PadDevices[1];
};

// The game's pad cache (small data).
extern cPadCache* PadCache;

#endif /* INPUT_PADCACHE_H */
