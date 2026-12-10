#include "common.h"
#include "sound/banksys.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("_Unknown/func_002B9FF8", func_002B9FF8__8cBankSys);
#ifdef SKIP_ASM
// Opens a level of play options for a sound (devvy: cBankSys::SFX_Begin; no source name for the overload).
void cBankSys::func_002B9FF8()
{
    OPTS_Open();
}
#endif
