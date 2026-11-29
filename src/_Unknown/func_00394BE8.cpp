#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/func_00394BE8", EnableWireMode__13cPS2BezierManb);
#ifdef SKIP_ASM
void cPS2BezierMan::EnableWireMode(bool enable)
{
    mWireModeEnabled = enable;
}
#endif
