#ifndef FE_FEREAL_H
#define FE_FEREAL_H

#include "common.h"
#include "vector.h"
#include "ai/rideranim.h"
#include "camera/camera.h"
#include "ui/uisound.h"
#include "fe/fadescreen.h"
#include "fe/feboltfilemanager.h"

class cUIEngine;

// Flags of the front end's movies to play (small data; see docs/unnamed_symbols.md).
extern unsigned int D_004A19CC;

// A 0xC-byte connection manager embedded in cRealFE; its real class name is not known.
struct tUnknownConnMan {
    void func_00263828(); // unnamed (see docs/unnamed_symbols.md): cRealFE::update calls it

    char Unknown0[0xC];
};
// The game connection manager; only what decompiled code uses is declared.
class cGameConnMan {
public:
    void func_00263CF0(); // unnamed (see docs/unnamed_symbols.md): cRealFE::update calls it
};
class cMoviePlayer;

// The front end's two riders, at cRealFE + 0xB0 (no source name).
struct tUnknownFERiderList {
    cFERider* func_001A0548(int index);
    // Unnamed (see docs/unnamed_symbols.md): cRealFE's purge and update call these.
    void func_001A04C8();
    void func_001A0498(); // cRealFE::load calls it
    void func_001A0608();
    // Unnamed (see docs/unnamed_symbols.md): both forward to one of the two riders.
    void func_001A0508(int index, int charID, int arg);
    void func_001A0570(int index, int visible);

    /* 0x0000 */ cFERider mRiders[2];
};

// The front end's 3D camera, at cRealFE + 0x10 (no source name). Only what decompiled code uses is declared.
struct tUnknownFECamera : public cSimpleCamera {
    // Unnamed (see docs/unnamed_symbols.md): points the camera from eye to target.
    void func_0015E050(const t4Vector& eye, const t4Vector& target);
};

// The front end's UI sounds (no source name; vtable D_00469348). Size 0x8.
class tUnknownFEUISound : public cUISoundInterface {
public:
    tUnknownFEUISound();
    virtual void playSound(int sound);

    /* 0x4 */ int Unknown04;
};

// The front end module with its real-time scenes (July 17 prototype name, vtable _vt$7cRealFE). Size 0xB5AE0.
// Only what decompiled code uses is declared.
class cRealFE : public cFadeScreen {
public:
    cRealFE();
    // Virtual order from _vt$7cRealFE.
    virtual ~cRealFE();
    virtual void load();
    virtual void purge();
    virtual int loseFocus();
    virtual void gainFocus();
    virtual void update();
    virtual int render();
    virtual void loadStartState();
    static void playAttractMovie() { D_004A19CC |= 4; }
    // Loads the front end's character animations into the animation database and the game's map.
    void func_001A2B00();
    void purgeCharAnimations();
    static void setStartState(int state) { mStartState = state; }
    tUnknownConnMan* getConnMan();

    static int mStartState;

    cGameConnMan* getGameConnMan();

    /* 0x0000C */ cUIEngine* mpUIEngine;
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
