#include "common.h"
#include "visualfx/speedboostfx.h"
#include "bx/memman.h"

INCLUDE_ASM("visualfx/speedboostfx", __13cSpeedBoostFXi);
#ifdef SKIP_ASM
cSpeedBoostFX::cSpeedBoostFX()
{
    mStreamBuf = new ("cSpeedBoostStreamerFX", 0, 0) tSpeedBoostStreamerSeg[20];
    reset();
}
#endif

INCLUDE_ASM("visualfx/speedboostfx", func_002E64C0);

INCLUDE_ASM("visualfx/speedboostfx", reset__13cSpeedBoostFX);

