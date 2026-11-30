#ifndef APT_APTFE_H
#define APT_APTFE_H

#include "common.h"
#include "vector.h"
#include "_Unknown/cAppModule.h"
#include "ai/rideranim.h"
#include "fe/feboltfilemanager.h"

// The front end's two riders, at cAptFE + 0xB0 (no source name).
struct tUnknownFERiderList {
    cFERider* func_001A0548(int index);
    // Unnamed (see docs/unnamed_symbols.md): both forward to one of the two riders.
    void func_001A0508(int index, int charID, int arg);
    void func_001A0570(int index, int visible);

    /* 0x0000 */ cFERider mRiders[2];
};

// The front end's 3D camera, at cAptFE + 0x10 (no source name). Only what decompiled code uses is declared.
struct tUnknownFECamera {
    // Unnamed (see docs/unnamed_symbols.md): points the camera from eye to target.
    void func_0015E050(const t4Vector& eye, const t4Vector& target);

    /* 0x00 */ float mFOV; // radians
    /* 0x04 */ char Unknown04[0x9C];
};

// The Apt (Flash movie) front end module. Only its size is known so far.
class cAptFE : public cAppModule {
public:
    cAptFE();

    /* 0x00004 */ char Unknown00004[0xC];
    /* 0x00010 */ tUnknownFECamera mCamera;
    /* 0x000B0 */ tUnknownFERiderList mRiders;
    /* 0x01A70 */ tUnknownBoltFileManager mBoltFiles;
    /* 0xB5AA0 */ char UnknownB5AA0[0x40];
};

#endif /* APT_APTFE_H */
