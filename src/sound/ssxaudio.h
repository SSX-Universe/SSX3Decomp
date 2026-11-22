#ifndef SOUND_SSXAUDIO_H
#define SOUND_SSXAUDIO_H

#include "common.h"

class cRider;

class cSSXAudio {
public:
    void CountdownStart();
    void RiderCreated(cRider* rider);
};

#endif /* SOUND_SSXAUDIO_H */
