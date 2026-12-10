#ifndef VISUALFX_BOLTONFXINTERFACE_H
#define VISUALFX_BOLTONFXINTERFACE_H

#pragma interface

#include "common.h"

class cAttachedEmitterFX;
class cRider;
class cFERider;

// One running bolt-on effect (no source name). Size 0xC.
struct tUnknownBoltOnSlot {
    tUnknownBoltOnSlot();

    /* 0x0 */ int mEmitterSlot; // cAttachedEmitterFX's slot, or -1
    /* 0x4 */ int Unknown4;     // the second argument of cAttachedEmitterFX::func_002F2130
    /* 0x8 */ int mType;        // its first argument
};

// The effects on a rider's bolt-on parts. The name is the retail allocation tag; only what decompiled code uses
// is declared. Size 0xC8.
class cBoltOnFXInterface {
public:
    cBoltOnFXInterface(cRider* rider, cAttachedEmitterFX* emitters);
    cBoltOnFXInterface(cFERider* rider, cAttachedEmitterFX* emitters);
    void BoltOnsHaveBeenUpdated(); // sets Unknown00
    void func_002ECAF0();                       // marks every slot free
    int func_002ECBC0(int type, int unknown);   // the slot running that effect, else starts it
    int func_002ECC28(int type, int unknown);   // starts the effect in a free slot; returns the slot, or 0
    // Starts the effects of the rider's fitted bolt-ons and stops the rest (unnamed; func_002ECF78 calls it
    // while Unknown00 is set).
    void func_002ECCB8();

    /* 0x00 */ int Unknown00; // set to 1
    /* 0x04 */ cRider* mRider;
    /* 0x08 */ cFERider* mFERider;
    /* 0x0C */ cAttachedEmitterFX* mEmitters;
    /* 0x10 */ tUnknownBoltOnSlot mSlots[15];
    /* 0xC4 */ // vtable pointer
    virtual ~cBoltOnFXInterface();
};

// Inline bodies (their out-of-line copies are in inline/boltonfxinterface_2F81E0).
inline void cBoltOnFXInterface::BoltOnsHaveBeenUpdated()
{
    Unknown00 = 1;
}

#endif /* VISUALFX_BOLTONFXINTERFACE_H */
