#ifndef MOVIE_MOVIEPLAYER_H
#define MOVIE_MOVIEPLAYER_H

#include "common.h"

namespace RCMP {
struct FRAME;
}

// The movie library's video driver. Only the slots decompiled code calls are described; none are identified.
struct VIDEO_DRIVER {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ // vtable pointer
    virtual ~VIDEO_DRIVER();
    virtual void unknownSlot2();
    virtual void unknownSlot3();
    virtual void unknownSlot4(RCMP::FRAME* frame); // cMoviePlayer::asyncRender passes the new frame
    virtual void unknownSlot5();
    virtual void unknownSlot6();
};
class cGraphicsMan;

// The graphics manager's draw layers (PSP values; only passed through here).
enum eGMDrawLayer {
    GM_DRAWLAYER_BACKGROUND = 0,
    GM_DRAWLAYER_SHADOW = 1,
    GM_DRAWLAYER_TRACK = 2,
    GM_DRAWLAYER_TRACK_BASE_SETUP = 3,
    GM_DRAWLAYER_TRACK_BASE_PATCHES = 4,
    GM_DRAWLAYER_TRACK_HIDETAIL_PATCHES = 5,
    GM_DRAWLAYER_TRACK_LODETAIL_PATCHES = 6,
    GM_DRAWLAYER_TRACK_MODELS = 7,
    GM_DRAWLAYER_TRAIL = 8,
    GM_DRAWLAYER_GAME = 9,
    GM_DRAWLAYER_VISIBILITY = 10,
    GM_DRAWLAYER_POSTGAME = 11,
    GM_DRAWLAYER_FX = 12,
    GM_DRAWLAYER_SCREENFX = 13,
    GM_DRAWLAYER_SCREENTINT = 14,
    GM_DRAWLAYER_OVERLAY0 = 15,
    GM_DRAWLAYER_OVERLAY1 = 16,
    GM_DRAWLAYER_OVERLAY2 = 17,
    GM_DRAWLAYER_OVERLAY3 = 18,
    GM_DRAWLAYER_OVERLAY4 = 19,
    GM_DRAWLAYER_OVERLAY5 = 20,
    GM_DRAWLAYER_OVERLAY6 = 21,
    GM_DRAWLAYER_OVERLAY7 = 22,
    GM_DRAWLAYER_OVERLAY8 = 23,
    GM_DRAWLAYER_OVERLAY9 = 24,
    GM_DRAWLAYER_OVERLAY10 = 25,
    GM_DRAWLAYER_OVERLAY11 = 26,
    GM_DRAWLAYER_OVERLAY12 = 27,
    GM_DRAWLAYER_OVERLAY13 = 28,
    GM_DRAWLAYER_OVERLAY14 = 29,
    GM_DRAWLAYER_OVERLAY15 = 30,
    GM_DRAWLAYER_OVERLAY16 = 31,
    GM_DRAWLAYER_OVERLAY17 = 32,
    GM_DRAWLAYER_OVERLAY18 = 33,
    GM_DRAWLAYER_OVERLAY19 = 34,
    GM_DRAWLAYER_OVERLAY20 = 35,
    GM_DRAWLAYER_OVERLAY21 = 36,
    GM_DRAWLAYER_OVERLAY22 = 37,
    GM_DRAWLAYER_MAX = 38,
};

// EA's movie library. The PS2 build keeps the PspAvPlayer name the PSP build uses.
namespace RCMP {
struct FRAME;

struct DECODER {
    void ReleaseFrame(FRAME* frame);
};

class PspAvPlayer {
public:
    ~PspAvPlayer();
    FRAME* GetFirstFrame(unsigned int flags, int timeout);
    DECODER* GetDecoder() const { return mDecoder; }
    int Pause();
    int UnPause();
    bool IsTimeForDecode();
    bool IsAudioFinished();
    float GetGoalFrame() const { return mGoalFrame; }
    FRAME* GetFrame(float frame);

    /* 0x00 */ char Unknown00[0x48];
    /* 0x48 */ float mGoalFrame;
    /* 0x4C */ char Unknown4C[0x18];
    /* 0x64 */ DECODER* mDecoder;
};

VIDEO_DRIVER* SSX_VD_create(DECODER* decoder, FRAME* frame, cGraphicsMan* graphics, eGMDrawLayer layer);
}

// How a movie is played (PSP layout; PS2 bools are 4 bytes). Size 0x24 on PS2.
struct tMoviePlayOptions {
    void SetDefaults();

    /* 0x00 */ const char* sVideoFileName;
    /* 0x04 */ const char* sAudioFileName;
    /* 0x08 */ bool bSoundOn;
    /* 0x0C */ bool bFullScreen;
    /* 0x10 */ bool bPreLoad;
    /* 0x14 */ bool bSoftware;
    /* 0x18 */ int iMemType;
    /* 0x1C */ int iDrawLayer;
    /* 0x20 */ float fPlaySpeed;
};

// The memory hooks the movie library allocates through. The PSP build has no name for the global.
struct tRealMemFuncs {
    /* 0x0 */ void* (*Alloc)(const char* name, int size, int align, int offset, int flags);
    /* 0x4 */ void (*Free)(void* ptr);
    /* 0x8 */ int Unknown8; // set to 0x400
};

extern tRealMemFuncs D_00509430; // the movie player's memory callbacks (name unknown; size 0xC)

// Plays an FMV. Only the members used by decompiled code are declared.
class cMoviePlayer {
public:
    cMoviePlayer();
    ~cMoviePlayer();
    // Opens the movie; false if it can't be played.
    bool init(tMoviePlayOptions& options);
    void purge();
    static void* SSXAllocMemFunc(const char* name, int size, int align, int offset, int flags);
    static void SSXFreeMemFunc(void* ptr);
    void startPlay();
    void syncPlay();
    bool asyncPlay();
    void asyncUpdate();
    void asyncPause();
    void asyncResume();
    void asyncRender(bool skip);
    bool isAsyncPaused() const { return mbPaused; }
    void SetSSXREALDefaults();

    /* 0x00 */ bool mbMovieFinished;
    /* 0x04 */ bool mbReDraw;
    /* 0x08 */ bool mbPaused;
    /* 0x0C */ RCMP::FRAME* mpCurrFrame;
    /* 0x10 */ float m_fSpeed;
    /* 0x14 */ tMoviePlayOptions m_PlayOp;
    /* 0x38 */ RCMP::PspAvPlayer* m_pPlayer; // the AV player
    /* 0x3C */ VIDEO_DRIVER* m_pVd;
    /* 0x40 */ bool mbNewFrame;

    static int m_isPlaying; // movies started
};

#endif /* MOVIE_MOVIEPLAYER_H */
