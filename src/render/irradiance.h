#ifndef RENDER_IRRADIANCE_H
#define RENDER_IRRADIANCE_H

#include "common.h"

class cIrradiance;

// The loaded lighting sets, looked up by name. Size 0x10. Only what decompiled code uses is declared.
class cIrradianceDataBase {
public:
    int GetIDByName(const char* name);

    /* 0x0 */ char Unknown0[0x10];

    static cIrradianceDataBase TheDataBase;
};

#endif /* RENDER_IRRADIANCE_H */
