#include "common.h"
#include "sound/banksys.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_002BA920", SFX_Play2DVol__8cBankSysiii);
#ifdef SKIP_ASM
// SFX_Play2D with the volume of the new play-options level set before the sound starts (PSP name).
int cBankSys::SFX_Play2DVol(int bank, int patch, int volume)
{
    SFX_Begin(bank, patch);
    OPTS_Vol(volume);
    return static_cast<cSSXAudio*>(this)->func_002906B8();
}
#endif
