#ifndef SOUND_AUDIOINTERFACE_H
#define SOUND_AUDIOINTERFACE_H

#include "common.h"

class cSSXAudio;
class cCamera;
class cSSXApp;
class cGame;
class cAI;
class cBE;
class cWorld;

// The audio system: every game-side audio call goes through bxAudio().
extern cSSXAudio* gSSXAudio;

// Static accessors the game uses to reach the audio system. Only the members decompiled so far are declared.
class cGame;

class cAudioInterface {
public:
    static cSSXAudio* bxAudio();
    static cCamera* getGameView(unsigned int view);
    static cSSXApp* getApp();
    static cGame* getGame();
    static cAI* getAI();
    static cBE* getBE();
    static int getNumGameView();
    static bool isInFE();
    static bool isInGame();
    static cWorld* getWorld();
};

#endif /* SOUND_AUDIOINTERFACE_H */
