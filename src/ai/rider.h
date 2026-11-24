#ifndef AI_RIDER_H
#define AI_RIDER_H

#include "common.h"
#include "vector.h"
#include "animation/animmodel.h"

// A rider on the mountain (player or AI). Only the members decompiled so far are declared; the PS2 layout is
// much smaller than the PSP build's, so offsets are the PS2 ones.
class cRider {
public:
    cAnimModel* getAnimModel() { return AnimModel; }
    t4Vector getHipPosition() const;
    bool isLoaded();
    void loadRider();
    void updateOverlapList();

    /* 0x000 */ char Unknown000[0x780];
    /* 0x780 */ cAnimModel* AnimModel;
    /* 0x784 */ char Unknown784[0xFC];
    /* 0x880 */ int LoadingState; // eLoadState in the PSP build (0x1424); 7 = loaded
    /* 0x884 */ char Unknown884[0x18];
    /* 0x89C */ int HipSkelIndex; // PSP 0x1438
};

#endif /* AI_RIDER_H */
