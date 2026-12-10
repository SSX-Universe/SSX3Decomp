#include "common.h"
#include "snd.h"
#include "sound/musicsys.h"
#include "sound/streamsys.h"

INCLUDE_ASM("_Unknown/func_002B1780", func_002B1780__FP11SNDPLAYOPTSiiPci);
#ifdef SKIP_ASM
int func_002B1780(SNDPLAYOPTS* opts, int requests, int priority, char* buffer, int size)
{
    gMusicSys->OPTS_Open();
    *gMusicSys->OPTS_Current() = *opts;
    gMusicSys->STREAM_CreateInstance(2, 0, buffer, size, requests, priority);
    gMusicSys->OPTS_Close();
    return gMusicSys->STREAM_GetHandle(2);
}
#endif
