#include "common.h"
#include "sound/banksys.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_002BA6B0", SFX_Play2D__8cBankSysii);
#ifdef SKIP_ASM
// Opens a level of play options for the bank and patch and starts the sound, returning its handle (PSP name;
// func_002906B8 is the PSP SFX_End, see docs/unnamed_symbols.md). cBankSys is cSSXAudio's primary base, so the
// cast does not move this.
int cBankSys::SFX_Play2D(int bank, int patch)
{
    SFX_Begin(bank, patch);
    return static_cast<cSSXAudio*>(this)->func_002906B8();
}
#endif
