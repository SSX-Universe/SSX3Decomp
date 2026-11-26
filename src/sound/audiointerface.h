#ifndef SOUND_AUDIOINTERFACE_H
#define SOUND_AUDIOINTERFACE_H

#include "common.h"

class cSSXAudio;
class cCamera;
class cSSXApp;

// The audio system (unnamed small-data global): every game-side audio call goes through bxAudio().
extern cSSXAudio* D_004A3500;

// Static accessors the game uses to reach the audio system. Only the members decompiled so far are declared.
class cAudioInterface {
public:
    static cSSXAudio* bxAudio();
    static cCamera* getGameView(unsigned int view);
    static cSSXApp* getApp();
    static int getNumGameView();
};

#endif /* SOUND_AUDIOINTERFACE_H */
