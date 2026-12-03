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

// Plays a menu sound through cSSXAudio (func_00294F78 is the PSP cSSXAudio::MenuSound).
INCLUDE_ASM("fe/fesound", playSound__8cOVSoundi);
#ifdef SKIP_ASM
void cOVSound::playSound(int sound)
{
    switch (sound) {
    case 1:
        cAudioInterface::bxAudio()->func_00294F78(0xB);
        break;
    case 2:
        cAudioInterface::bxAudio()->func_00294F78(0xC);
        break;
    case 3:
        cAudioInterface::bxAudio()->func_00294F78(0xA);
        break;
    case 4:
        cAudioInterface::bxAudio()->func_00294F78(0xD);
        break;
    case 5:
        cAudioInterface::bxAudio()->func_00294F78(9);
        break;
    case 6:
        cAudioInterface::bxAudio()->func_00294F78(9);
        break;
    }
}
#endif
