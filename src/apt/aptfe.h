#ifndef APT_APTFE_H
#define APT_APTFE_H

#include "common.h"
#include "_Unknown/cAppModule.h"

// The Apt (Flash movie) front end module. Only its size is known so far.
class cAptFE : public cAppModule {
public:
    cAptFE();

    /* 0x00004 */ char Unknown00004[0xB5ADC];
};

#endif /* APT_APTFE_H */
