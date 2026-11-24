#ifndef BE_BEINTNETWORK_H
#define BE_BEINTNETWORK_H

#include "common.h"

class cBENetworkInterface
{
public:
    /* 0x000 */ cBENetworkInterface* instance;
    /* 0x004 */ char networkOpt[0x330]; // Size based on PSP structure, but we don't need to know exact members for this function
    
    // Methods
    int getSyncDataSize() const;
};

#endif
