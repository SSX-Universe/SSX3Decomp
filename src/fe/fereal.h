#ifndef FE_FEREAL_H
#define FE_FEREAL_H

#include "common.h"
#include "vector.h"
#include "ai/rideranim.h"
#include "fe/fadescreen.h"
#include "fe/feboltfilemanager.h"

// Flags of the front end's movies to play (small data; see docs/unnamed_symbols.md).
extern unsigned int D_004A19CC;

// A 0xC-byte connection manager embedded in cRealFE; its real class name is not known.
struct tUnknownConnMan {
    char Unknown0[0xC];
};
class cGameConnMan;
class cMoviePlayer;

// The front end's two riders, at cRealFE + 0xB0 (no source name).
struct tUnknownFERiderList {
    cFERider* func_001A0548(int index);
    // Unnamed (see docs/unnamed_symbols.md): both forward to one of the two riders.
    void func_001A0508(int index, int charID, int arg);
    void func_001A0570(int index, int visible);

    /* 0x0000 */ cFERider mRiders[2];
};

// The front end's 3D camera, at cRealFE + 0x10 (no source name). Only what decompiled code uses is declared.
struct tUnknownFECamera {
    // Unnamed (see docs/unnamed_symbols.md): points the camera from eye to target.
    void func_0015E050(const t4Vector& eye, const t4Vector& target);

    /* 0x00 */ float mFOV; // radians
    /* 0x04 */ char Unknown04[0x9C];
};

// The front end module with its real-time scenes (July 17 prototype name, vtable _vt$7cRealFE). Size 0xB5AE0.
// Only what decompiled code uses is declared.
class cRealFE : public cFadeScreen {
public:
    cRealFE();
    int loseFocus();
    static void playAttractMovie() { D_004A19CC |= 4; }
    // Loads the front end's character animations into the animation database and the game's map.
    static void func_001A2B00();
    static void purgeCharAnimations();
    static void setStartState(int state) { mStartState = state; }
    tUnknownConnMan* getConnMan();

    static int mStartState;

    cGameConnMan* getGameConnMan();

    /* 0x0000C */ char Unknown0000C[0x4];
    /* 0x00010 */ tUnknownFECamera mCamera;
    /* 0x000B0 */ tUnknownFERiderList mRiders;
    /* 0x01A70 */ tUnknownBoltFileManager mBoltFiles;
    /* 0xB5AA0 */ char UnknownB5AA0[0x10];
    /* 0xB5AB0 */ tUnknownConnMan ConnMan;
    // The embedded game connection manager; its class isn't laid out yet.
    /* 0xB5ABC */ char UnknownB5ABC[0x18];
    /* 0xB5AD4 */ cMoviePlayer* mpMoviePlayer;
    /* 0xB5AD8 */ bool mMovieSkippable;
    /* 0xB5ADC */ int mWaitRenderNum;
};

#endif /* FE_FEREAL_H */
