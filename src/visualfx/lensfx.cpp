#include "common.h"
#include "visualfx/lensfx.h"

INCLUDE_ASM("visualfx/lensfx", __10cLensFxMan);

INCLUDE_ASM("visualfx/lensfx", Reset__10cLensFxMani);
#ifdef SKIP_ASM
void cLensFxMan::Reset(int view)
{
    mNumHalo[view] = 0;
}
#endif

INCLUDE_ASM("visualfx/lensfx", AddHalo__10cLensFxManP11tHaloRecordi);

INCLUDE_ASM("visualfx/lensfx", AddLightHalos__10cLensFxManPPC11tHaloRecordi11GMClipCodesi);

INCLUDE_ASM("visualfx/lensfx", func_002E3060);

