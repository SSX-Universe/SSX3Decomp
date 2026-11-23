#ifndef SOUND_SSXAUDIO_H
#define SOUND_SSXAUDIO_H

#include "common.h"

class cRider;

class cSSXAudio {
public:
    void CountdownStart();
    void RiderCreated(cRider* rider);
    int BEAudioModeToAudioMode(unsigned char mode);
};

#endif /* SOUND_SSXAUDIO_H */
