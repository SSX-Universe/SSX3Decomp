#ifndef MOVIE_MOVIEPLAYER_H
#define MOVIE_MOVIEPLAYER_H

#include "common.h"

struct VIDEO_DRIVER;

// EA's movie library. The PS2 build keeps the PspAvPlayer name the PSP build uses.
namespace RCMP {
class PspAvPlayer {
public:
    int Pause();
    int UnPause();
};
}

// Plays an FMV. Only the members used by decompiled code are declared.
class cMoviePlayer {
public:
    static void* SSXAllocMemFunc(const char* name, int size, int align, int offset, int flags);
    static void SSXFreeMemFunc(void* ptr);
    void startPlay();
    bool asyncPlay();
    void asyncUpdate();
    void asyncPause();
    void asyncResume();

    /* 0x00 */ bool mbMovieFinished;
    /* 0x04 */ char Unknown04[0x4];
    /* 0x08 */ bool mbPaused;
    /* 0x0C */ char Unknown0C[0x2C];
    /* 0x38 */ RCMP::PspAvPlayer* m_pPlayer; // the AV player
    /* 0x3C */ VIDEO_DRIVER* m_pVd;
};

#endif /* MOVIE_MOVIEPLAYER_H */
