#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C54C0", CapOutputMode__Q23Snd6SystemQ23Snd10OutputModePi);
#ifdef SKIP_ASM
Snd::Result Snd::System::CapOutputMode(OutputMode mode, int* psupported)
{
    SNDSYSOPTS sso;
    *psupported = 0;
    SNDSYS_getopts(&sso);
    switch (mode) {
    case OUTPUTMODE_STEREO:
        if ((unsigned char)sso.cap[5] >= 2) {
            *psupported = 1;
        }
        break;
    case OUTPUTMODE_MONO:
    case OUTPUTMODE_DTS4POINT0:
    case OUTPUTMODE_DTS5POINT1:
    case OUTPUTMODE_PROLOGIC2:
        *psupported = 1;
        break;
    }
    return RESULT_OK;
}
#endif
