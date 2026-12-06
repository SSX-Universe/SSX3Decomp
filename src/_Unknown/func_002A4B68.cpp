#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_002A4B68", func_002A4B68__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A4B68()
{
    if (GetMusicSys()->func_002B49E0() == 0x191) {
        func_002B11B0(GetSpeechSys(), 0);
    }
}
#endif
