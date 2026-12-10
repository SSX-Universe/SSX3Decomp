// Out-of-line copies of the inlines in banksys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002BA208.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "banksys.h"
#endif
#include "sound/banksys.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("inline/banksys_2BA448", SFX_Begin__8cBankSysii);

INCLUDE_ASM("inline/banksys_2BA448", SFX_Play2D__8cBankSysii);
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

INCLUDE_ASM("inline/banksys_2BA448", SFX_Play2DVol__8cBankSysiii);
#ifdef SKIP_ASM
// SFX_Play2D with the volume of the new play-options level set before the sound starts (PSP name).
int cBankSys::SFX_Play2DVol(int bank, int patch, int volume)
{
    SFX_Begin(bank, patch);
    OPTS_Vol(volume);
    return static_cast<cSSXAudio*>(this)->func_002906B8();
}
#endif
