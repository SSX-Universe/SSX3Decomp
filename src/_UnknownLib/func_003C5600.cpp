#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5600", SetOutputMode__Q23Snd6SystemQ23Snd10OutputMode);
#ifdef SKIP_ASM
extern Snd::OutputMode sndoutputmode;

Snd::Result Snd::System::SetOutputMode(OutputMode mode)
{
    int modesupported;
    CapOutputMode(mode, &modesupported);
    if (modesupported == 0) {
        return RESULT_ERR_INVOPT;
    }
    sndoutputmode = mode;
    return RESULT_OK;
}
#endif
