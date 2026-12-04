#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00294F78", MenuSound__9cSSXAudio14eMenuSoundType);
#ifdef SKIP_ASM
// Plays the sound for a menu event; the front-end and in-game menus share their sounds, and the text scrolling
// and selecting events have none on the PS2.
void cSSXAudio::MenuSound(eMenuSoundType type)
{
    int sound = -1;
    switch (type) {
    case keMenuSoundType_FEScrollText:
    case keMenuSoundType_FESelectText:
        sound = -1;
        break;
    case keMenuSoundType_FEChallenge:
        sound = 0x10;
        break;
    case keMenuSoundType_FEMail:
        sound = 0x11;
        break;
    case keMenuSoundType_FEForward:
    case keMenuSoundType_IGForward:
        sound = 3;
        break;
    case keMenuSoundType_FEBack:
    case keMenuSoundType_IGBack:
        sound = 4;
        break;
    case keMenuSoundType_FELeftRight:
    case keMenuSoundType_IGLeftRight:
        sound = 2;
        break;
    case keMenuSoundType_FEUpDown:
    case keMenuSoundType_IGUpDown:
        sound = 1;
        break;
    case keMenuSoundType_FEError:
    case keMenuSoundType_IGError:
        sound = 0xD;
        break;
    case keMenuSoundType_IGOverlayPopup:
        sound = 0x12;
        break;
    case keMenuSoundType_SnowSwoosh:
        sound = 7;
        break;
    }
    if (sound != -1) {
        func_002BA6B0(0, sound);
    }
}
#endif
