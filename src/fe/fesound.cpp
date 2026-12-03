#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "fe/fesound.h"

INCLUDE_ASM("fe/fesound", __8cOVSound);
#ifdef SKIP_ASM
cOVSound::cOVSound()
{
    mDummyVar = 0;
}
#endif

// Plays a menu sound through cSSXAudio (cSSXAudio::MenuSound).
INCLUDE_ASM("fe/fesound", playSound__8cOVSoundi);
#ifdef SKIP_ASM
void cOVSound::playSound(int sound)
{
    switch (sound) {
    case 1:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGLeftRight);
        break;
    case 2:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGUpDown);
        break;
    case 3:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGBack);
        break;
    case 4:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGError);
        break;
    case 5:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGForward);
        break;
    case 6:
        cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_IGForward);
        break;
    }
}
#endif
