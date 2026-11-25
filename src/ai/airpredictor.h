#ifndef AI_AIRPREDICTOR_H
#define AI_AIRPREDICTOR_H

#include "common.h"
#include "vector.h"

// Predicts a rider's flight and landing. Size 0xB0. Only the members used by decompiled code are declared.
class cAirPredictor {
public:
    void initLaunch(const t4Vector& launchPos, const t4Vector& launchVel);

    /* 0x00 */ char Unknown00[0x50];
    /* 0x50 */ t4Vector CurSimPos;
    /* 0x60 */ t4Vector CurSimVel;
    /* 0x70 */ t4Vector PrevTickPos;
    /* 0x80 */ t4Vector PrevTickVel;
    /* 0x90 */ int GuessLandSurface;
    /* 0x94 */ short SurfaceFlags;
    /* 0x98 */ float TotalAirTime;
    /* 0x9C */ float ApexTime;
    /* 0xA0 */ float CurAirTime;
    /* 0xA4 */ float PrevTickTime;
    /* 0xA8 */ float TerminalVel;
    /* 0xAC */ int SimState;
};

#endif /* AI_AIRPREDICTOR_H */
