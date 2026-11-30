#include "common.h"
#include "visualfx/lensfx.h"

INCLUDE_ASM("visualfx/lensfx", Render__10cLightHaloi);

INCLUDE_ASM("visualfx/lensfx", func_002E2B00);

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
// Adds a halo to the view's list, off screen and with no Z sample requested.
void cLensFxMan::AddHalo(tHaloRecord* halo, int view)
{
    int n = mNumHalo[view];
    mLightHalo[view][n].mpHalo = halo;
    mLightHalo[view][n].mbOnScreen = 0;
    mLightHalo[view][n].mbRequestZSample = 0;
    mLightHalo[view][n].mAngle = 0.0f;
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

INCLUDE_ASM("visualfx/lensfx", render__10cLensFxMani);

INCLUDE_ASM("visualfx/lensfx", func_002E3110);

INCLUDE_ASM("visualfx/lensfx", func_002E3130);

INCLUDE_ASM("visualfx/lensfx", ProcessLens__10cLensFxMani);

INCLUDE_ASM("visualfx/lensfx", DrawLens__10cLensFxMani);

