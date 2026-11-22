#ifndef FE_DEBUGFE_H
#define FE_DEBUGFE_H

#include "common.h"

class cBackgroundMan {
public:
    cBackgroundMan();

private:
    /* 0x00 */ int* mpiImageTID;
    /* 0x04 */ int miNumImage;
    /* 0x08 */ int miActiveImage;
};

#endif
