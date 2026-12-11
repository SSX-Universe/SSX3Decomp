#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"

INCLUDE_ASM("_UnknownLib/func_003C5538", GetOutputModeName__Q23Snd6SystemQ23Snd10OutputModePPCc);
#ifdef SKIP_ASM
extern char D_004958C8[];
extern char D_004958D0[];
extern char D_004958D8[];
extern char D_004958E0[];
extern char D_004958E8[];
extern char D_004958F0[];
extern char D_004958F8[];
extern char D_00495910[];
extern char D_00495920[];

Snd::Result Snd::System::GetOutputModeName(OutputMode mode, const char** pmodename)
{
    switch (mode) {
    case OUTPUTMODE_MONO:
        *pmodename = D_004958C8;
        break;
    case OUTPUTMODE_STEREO:
        *pmodename = D_004958D0;
        break;
    case OUTPUTMODE_4POINT0:
        *pmodename = D_004958D8;
        break;
    case OUTPUTMODE_5POINT1:
        *pmodename = D_004958E0;
        break;
    case OUTPUTMODE_DTS4POINT0:
        *pmodename = D_004958E8;
        break;
    case OUTPUTMODE_DTS5POINT1:
        *pmodename = D_004958F0;
        break;
    case OUTPUTMODE_DD5POINT1:
        *pmodename = D_004958F8;
        break;
    case OUTPUTMODE_PROLOGIC:
        *pmodename = D_00495910;
        break;
    case OUTPUTMODE_PROLOGIC2:
        *pmodename = D_00495920;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif
