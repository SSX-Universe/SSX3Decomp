#ifndef UTIL_SSXSTATSMAN_H
#define UTIL_SSXSTATSMAN_H

#include "common.h"
#include "vector.h"

// The SSX stats manager (PSP names). The PS2 build keeps only stubs of the PSP build's stat cameras and has no
// data: the cameras are empty and the queries return zero.
class cSSXStatsMan {
public:
    cSSXStatsMan();
    static cSSXStatsMan* construct();
    void update();
    void render();
    void nextCamera();
    void prevCamera();
    t4Vector playerPosition();
    t4Vector playerFacing();
    t4Vector cameraPosition();
    float cameraPitch();
    float cameraHeading();
};

extern cSSXStatsMan* gSSXStatsMan; // PSP name: the instance the constructor registers
cSSXStatsMan* SSXStatsMan();       // PSP name: returns gSSXStatsMan

#endif /* UTIL_SSXSTATSMAN_H */
