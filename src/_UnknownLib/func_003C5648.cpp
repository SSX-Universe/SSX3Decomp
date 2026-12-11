#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5648", GetOutputMode__Q23Snd6SystemPQ23Snd10OutputMode);
#ifdef SKIP_ASM
extern Snd::OutputMode sndoutputmode;

Snd::Result Snd::System::GetOutputMode(OutputMode* pmode)
{
    *pmode = sndoutputmode;
    return RESULT_OK;
}
#endif
