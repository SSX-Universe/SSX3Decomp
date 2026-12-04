#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_overhead);
#ifdef SKIP_ASM
int SNDPKTPLAY_overhead(int channels)
{
    return SNDPKTPLAYI_overhead(channels) + SNDPLATFORM_packetoverhead();
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_create);

INCLUDE_ASM("snd/cmn/spktplay", func_003C6760);

INCLUDE_ASM("snd/cmn/spktplay", func_003C6AB8);

INCLUDE_ASM("snd/cmn/spktplay", func_003C6C28);

INCLUDE_ASM("snd/cmn/spktplay", func_003C6C98);

INCLUDE_ASM("snd/cmn/spktplay", func_003C6CC0);

INCLUDE_ASM("snd/cmn/spktplay", func_003C6CE0);

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_stop);
