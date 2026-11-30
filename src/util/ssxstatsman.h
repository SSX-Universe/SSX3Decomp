#ifndef UTIL_SSXSTATSMAN_H
#define UTIL_SSXSTATSMAN_H

#include "common.h"

// The SSX stats manager (members not decompiled yet). update and render are empty on the PS2.
class cSSXStatsMan {
public:
    static cSSXStatsMan* construct(); // PSP name
    void update();
    void render();

    char Unknown0[4];
};

#endif /* UTIL_SSXSTATSMAN_H */
