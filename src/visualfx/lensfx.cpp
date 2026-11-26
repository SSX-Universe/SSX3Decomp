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
#ifdef SKIP_ASM
// Same behaviour, partial (see docs/problematic_functions.md).
void cLensFxMan::AddHalo(tHaloRecord* halo, int view)
{
    cLightHalo* light = &mLightHalo[view][mNumHalo[view]];
    light->mpHalo = halo;
    light->mbOnScreen = 0;
    light->mbRequestZSample = 0;
    light->mAngle = 0.0f;
    mNumHalo[view]++;
}
#endif

INCLUDE_ASM("visualfx/lensfx", AddLightHalos__10cLensFxManPPC11tHaloRecordi11GMClipCodesi);
#ifdef SKIP_ASM
void cLensFxMan::AddLightHalos(const tHaloRecord** halos, int numHalos, GMClipCodes clipCodes, int view)
{
    for (int i = 0; i < numHalos; i++) {
        AddHalo(const_cast<tHaloRecord*>(halos[i]), view);
    }
}
#endif

INCLUDE_ASM("visualfx/lensfx", func_002E3060);

