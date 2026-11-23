#ifndef AI_RIDER_H
#define AI_RIDER_H

#include "common.h"

class cAnimModel;

// A rider on the mountain (player or AI). Only the members decompiled so far are declared; the PS2 layout is
// much smaller than the PSP build's, so offsets are the PS2 ones.
class cRider {
public:
    cAnimModel* getAnimModel() { return AnimModel; }

    /* 0x000 */ char Unknown000[0x780];
    /* 0x780 */ cAnimModel* AnimModel;
};

#endif /* AI_RIDER_H */
