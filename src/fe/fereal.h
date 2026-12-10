#ifndef FE_FEREAL_H
#define FE_FEREAL_H

#pragma interface

#include "common.h"
#include "vector.h"
#include "ai/rideranim.h"
#include "camera/camera.h"
#include "ui/uisound.h"
#include "fe/fe.h"

class cUIEngine;

// A 0xC-byte connection manager embedded in cRealFE; its real class name is not known. Its constructor
// clears 0x0 and sets a vtable (D_004810C8) at 0x8.
struct tUnknownConnMan {
    tUnknownConnMan();
    void update(); // unnamed (see docs/unnamed_symbols.md): cRealFE::update calls it
    // Unnamed: starts the network connection with a saved setting; the timeout is 60 s on broadband, else 180 s.
    void connect(int netConn); // descriptive name
    // Unnamed: resets the buddy and lobby managers and, unless the connection state is 1, disconnects, posts a
    // NetErrorEvent for a nonzero error and clears Unknown0.
    void disconnect(int error); // descriptive name

    /* 0x0 */ int Unknown0; // 1 while connecting or connected
    /* 0x4 */ float Unknown4; // the connection timeout in seconds
    virtual ~tUnknownConnMan(); // vtable pointer at 0x8
};
// The game connection manager, embedded in cRealFE. Size 0x18; only what decompiled code uses is declared.
// Its vtable (_vt$12cGameConnMan) holds only the destructor, so its vptr follows the data, at 0x14.
class cGameConnMan {
public:
    cGameConnMan();
    virtual ~cGameConnMan();
    void update(); // unnamed (see docs/unnamed_symbols.md): cRealFE::update calls it
    bool func_unknownTimedOut() const { return Unknown10 < 0.0f; } // inline in retail; no name known

    /* 0x00 */ int Unknown0;   // the state: 1 once connecting
    /* 0x04 */ int Unknown04;  // the race channel
    /* 0x08 */ bool Unknown08; // this console hosts
    /* 0x0C */ int Unknown0C;  // the cancel flag
    /* 0x10 */ float Unknown10; // the connection timeout
};
class cMoviePlayer;

// The front end's UI sounds (no source name; vtable D_00469348). Size 0x8.
class tUnknownFEUISound : public cUISoundInterface {
public:
    tUnknownFEUISound();
    virtual ~tUnknownFEUISound();
    virtual void playSound(int sound);
    virtual void soundInitialize();
    virtual void soundShutdown();

    /* 0x4 */ int Unknown04;
};

// The front end module with its real-time scenes (July 17 prototype name, vtable _vt$7cRealFE). Size 0xB5AE0.
// Only what decompiled code uses is declared.
class cRealFE : public cFE {
public:
    cRealFE();
    // Virtual order from _vt$7cRealFE.
    virtual ~cRealFE();
    virtual void load();
    virtual void purge();
    virtual bool loseFocus();
    virtual void gainFocus();
    virtual void update();
    virtual bool render();
    virtual void loadStartState();
    static void playAttractMovie() { mMovieList |= 4; }
    // Loads the front end's character animations into the animation database and the game's map.
    void loadCharAnimations();
    void purgeCharAnimations();
    static void setStartState(int state) { mStartState = state; }
    static int getStartState() { return mStartState; } // July 17 prototype name
    tUnknownConnMan* getConnMan();

    static int mStartState;
    // The movies still to play, as movie play flags (PSP name).
    static unsigned int mMovieList;

    cGameConnMan* getGameConnMan();

    /* 0xB5AB0 */ tUnknownConnMan ConnMan;
    /* 0xB5ABC */ cGameConnMan GameConnMan;
    /* 0xB5AD4 */ cMoviePlayer* mpMoviePlayer;
    /* 0xB5AD8 */ bool mMovieSkippable;
    /* 0xB5ADC */ int mWaitRenderNum;
};


// Out-of-line copies in inline/fereal_1DCCD8 (#pragma implementation).

inline tUnknownConnMan* cRealFE::getConnMan()
{
    return &ConnMan;
}

inline cGameConnMan* cRealFE::getGameConnMan()
{
    return &GameConnMan;
}


// Out-of-line copies in inline/fereal_1E0740 (#pragma implementation).

inline tUnknownFEUISound::~tUnknownFEUISound()
{
}

inline void tUnknownFEUISound::soundInitialize()
{
}

inline void tUnknownFEUISound::soundShutdown()
{
}

#endif /* FE_FEREAL_H */
