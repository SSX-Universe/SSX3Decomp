#include "common.h"
#include "visualfx/lensfx.h"
#include "render/graphicsman.h"

// Set while the lens effect manager exists (small data, unnamed).
extern int D_004A3B18;

INCLUDE_ASM("visualfx/lensfx", Render__10cLightHaloi);

INCLUDE_ASM("visualfx/lensfx", Process__10cLightHaloR9tViewInfo);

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
    mLightHalo[0][view][n].mpHalo = halo;
    mLightHalo[0][view][n].mbOnScreen = 0;
    mLightHalo[0][view][n].mbRequestZSample = 0;
    mLightHalo[0][view][n].mAngle = 0.0f;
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

INCLUDE_ASM("visualfx/lensfx", _$_10cLensFxMan);
#ifdef SKIP_ASM
cLensFxMan::~cLensFxMan()
{
    cGraphicsMan::TheGraphicsMan->UnknownVirtual117(0, 0);
    D_004A3B18 = 0;
}
#endif

INCLUDE_ASM("visualfx/lensfx", render__10cLensFxMani);
#ifdef SKIP_ASM
void cLensFxMan::render(int view)
{
    ProcessLens(view);
    DrawLens(view);
}
#endif

INCLUDE_ASM("visualfx/lensfx", func_002E3110__10cLensFxManPv);
#ifdef SKIP_ASM
void cLensFxMan::func_002E3110(void* data)
{
    static_cast<cLensFxMan*>(data)->func_002E3130();
}
#endif

INCLUDE_ASM("visualfx/lensfx", func_002E3130__10cLensFxMan);

INCLUDE_ASM("visualfx/lensfx", ProcessLens__10cLensFxMani);
#ifdef SKIP_ASM
// Takes the viewport's camera, then projects the view's halos with it.
void cLensFxMan::ProcessLens(int view)
{
    cGraphicsMan* graphics = cGraphicsMan::TheGraphicsMan;
    mViewInfo.mViewRect = graphics->GetViewportWindow();
    mViewInfo.mViewMat = graphics->UnknownVirtual35();
    graphics->UnknownVirtual30(&mViewInfo.mFOV, &mViewInfo.mZNear, &mViewInfo.mZFar);
    cSunHalo* sun = mSunHalo[0];
    sun[view].Process(mViewInfo, view);
    cLightHalo (*lights)[256] = mLightHalo[0];
    for (int i = 0; i < mNumHalo[view]; i++) {
        lights[view][i].Process(mViewInfo);
    }
}
#endif

INCLUDE_ASM("visualfx/lensfx", DrawLens__10cLensFxMani);
#ifdef SKIP_ASM
void cLensFxMan::DrawLens(int view)
{
    if (D_004A3B18) {
        cSunHalo* sun = mSunHalo[0];
        sun[view].Render(mViewInfo, view);
    }
    beginDrawFrame();
    for (int i = 0; i < mNumHalo[view]; i++) {
        if (mLightHalo[0][view][i].mbOnScreen) {
            mLightHalo[0][view][i].Render(view);
        }
    }
    endDrawFrame();
}
#endif

