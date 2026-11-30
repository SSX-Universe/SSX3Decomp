#ifndef VISUALFX_BOLTONFXINTERFACE_H
#define VISUALFX_BOLTONFXINTERFACE_H

#include "common.h"

class cAttachedEmitterFX;

// The effects on a rider's bolt-on parts. The name is the retail allocation tag; only what decompiled code uses
// is declared. Size 0xC8.
class cBoltOnFXInterface {
public:
    cBoltOnFXInterface(class cFERider* rider, cAttachedEmitterFX* emitters);

    /* 0x00 */ char Unknown00[0xC4];
    /* 0xC4 */ // vtable pointer
    virtual ~cBoltOnFXInterface();
};

#endif /* VISUALFX_BOLTONFXINTERFACE_H */
