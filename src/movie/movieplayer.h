#ifndef MOVIE_MOVIEPLAYER_H
#define MOVIE_MOVIEPLAYER_H

#include "common.h"

// Plays an FMV. Only the members used by decompiled code are declared.
class cMoviePlayer {
public:
    void startPlay();
    bool asyncPlay();
    void asyncUpdate();

    /* 0x00 */ char Unknown00[0x38];
    /* 0x38 */ void* m_pPlayer; // the AV player
};

#endif /* MOVIE_MOVIEPLAYER_H */
