#include "common.h"
#include "visualfx/lensfx.h"
#include "render/graphicsman.h"
#include "world/chunkresolve.h"
#include "eamath.h"

// Set while the lens effect manager exists (small data, unnamed).

// The world radius of a halo of the given type (bits 4-6 of its flags). Out of line in the PSP build, where it
// takes an int; the PS2 switch compares unsigned.
inline float cLensFxMan::getHaloRadius(unsigned int type)
{
    float radius = 0.0f;
    switch (type) {
    case 0x10:
        radius = 100.0f;
        break;
    case 0x20:
        radius = 80.0f;
        break;
    case 0x40:
        radius = 200.0f;
        break;
    }
    return radius;
}

INCLUDE_ASM("visualfx/lensfx", getHaloRadius__10cLensFxMani);
#ifdef SKIP_ASM
// The radius of a halo of the given type (bits 4-6 of its flags); the halo render code uses the same values.
float cLensFxMan::getHaloRadius(int type)
{
    switch (type) {
    case 0x10:
        return 180.0f;
    case 0x20:
        return 100.0f;
    case 0x40:
        return 350.0f;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("visualfx/lensfx", __10cLightHalo);
#ifdef SKIP_ASM
// visualfx/lensfx: called for each of cLensFxMan's queued halos and as cSunHalo's base constructor.
cLightHalo::cLightHalo()
{
}
#endif

INCLUDE_ASM("visualfx/lensfx", Render__10cLightHaloi);
#ifdef SKIP_ASM
// Draws the halo as a rotated sprite in its normalised colour. A halo with a Z sample fades by the view's occlusion
// and is depth tested; the others are drawn at full alpha.
void cLightHalo::Render(int view)
{
    if (!mbOnScreen) {
        return;
    }
    t3Vector rgb = !mpHalo->m_fvColor;
    tARGB colour;
    colour.R = rgb.Vector.X;
    colour.G = rgb.Vector.Y;
    colour.B = rgb.Vector.Z;
    cGraphicsMan* graphics = GrMan;
    if (mbRequestZSample) {
        colour.A = mpHalo->m_fOcclude[view];
        graphics->SetPixelTest(GM_DEPTH_ALWAYS, GM_ATEST_NONE, 0x14);
    } else {
        colour.A = 1.0f;
        graphics->SetPixelTest(GM_DEPTH_GREATER_EQUAL, GM_ATEST_NONE, 0x14);
    }
    if (colour.A <= 0.0f) {
        return;
    }
    float radius = 0.0f;
    switch (mpHalo->m_iFlags & 0x70) {
    case 0x10:
        radius = 180.0f;
        graphics->SetTexture(graphics->getEffectTexMap(0x35), 0);
        break;
    case 0x20:
        radius = 100.0f;
        graphics->SetTexture(graphics->getEffectTexMap(0x36), 0);
        break;
    case 0x40:
        radius = 350.0f;
        graphics->SetTexture(graphics->getEffectTexMap(0x35), 0);
        break;
    }
    graphics->DrawRotatedSprite(t4Vector(mpHalo->m_fvWorldPos, 1.0f), t2Vector(radius, radius), t2Vector(0.0f, 0.0f),
                               t2Vector(1.0f, 1.0f), colour, mAngle, 2);
}
#endif

INCLUDE_ASM("visualfx/lensfx", Process__10cLightHaloR9tViewInfo);
#ifdef SKIP_ASM
// Projects the halo: off-screen halos are dropped, near ones get a box around them to sample the Z buffer in, and
// its depth is taken a radius towards the camera.
void cLightHalo::Process(tViewInfo& ViewInfo)
{
    cGraphicsMan* graphics = GrMan;
    t4Vector pos(mpHalo->m_fvWorldPos, 1.0f);
    if (graphics->GetOutCode(pos)) {
        mbOnScreen = 0;
        mbRequestZSample = 0;
        return;
    }
    mbOnScreen = 1;
    t4Vector screen = graphics->GetScreenCoord(pos);
    float scale = screen.Vector.Z * 5.96046519e-08f;
    if (scale <= 0.005f) {
        return;
    }
    mbRequestZSample = 1;
    int w = static_cast<int>(scale * 800.0f);
    int h = static_cast<int>(scale * 400.0f);
    w = bracket(1, w, 16);
    h = bracket(1, h, 8);
    mZRect.X = screen.Vector.X - (w >> 1);
    mZRect.Y = screen.Vector.Y - (h >> 1);
    mZRect.W = w;
    mZRect.H = h;
    mZSRect.X = screen.Vector.X - 8.0f;
    mZSRect.Y = screen.Vector.Y - 4.0f;
    mZSRect.W = 16.0f;
    mZSRect.H = 8.0f;
    mZSRect.X = bracket(0.0f, mZSRect.X, ViewInfo.mViewRect.X + ViewInfo.mViewRect.W - 16.0f);
    mZSRect.Y = bracket(0.0f, mZSRect.Y, ViewInfo.mViewRect.Y + ViewInfo.mViewRect.H - 8.0f);
    float radius = cLensFxMan::getHaloRadius(mpHalo->m_iFlags & 0x70);
    t3Vector toCamera(ViewInfo.mViewMat.Matrix.M[0][2], ViewInfo.mViewMat.Matrix.M[1][2],
                      ViewInfo.mViewMat.Matrix.M[2][2]);
    t4Vector front = pos - t4Vector(toCamera * radius, 0.0f);
    mZDist = graphics->GetScreenCoord(front).Vector.Z;
    float frac = screen.Vector.X - ViewInfo.mViewRect.X;
    frac = (frac + frac) / ViewInfo.mViewRect.W - 1.0f;
    mAngle = frac * 1.5707964f;
}
#endif

INCLUDE_ASM("visualfx/lensfx", __10cLensFxMan);
#ifdef SKIP_ASM
// The halo arrays run their constructor loops; the manager then registers its draw frame callback.
cLensFxMan::cLensFxMan()
{
    mbLocked = 1;
    for (int i = 0; i < 1; i++) {
        mNumHalo[i][0] = 0;
        mNumHalo[i][1] = 0;
    }
    GrMan->SetLensFXCallBack(_drawFrameCallBack, this);
    cLensFxMan::mbDrawSun = 1;
}
#endif

INCLUDE_ASM("visualfx/lensfx", Reset__10cLensFxMani);
#ifdef SKIP_ASM
void cLensFxMan::Reset(int ViewID)
{
    mNumHalo[0][ViewID] = 0;
}
#endif

INCLUDE_ASM("visualfx/lensfx", AddHalo__10cLensFxManP11tHaloRecordi);
#ifdef SKIP_ASM
// Adds a halo to the view's list, off screen and with no Z sample requested.
void cLensFxMan::AddHalo(tHaloRecord* halo, int view)
{
    int n = mNumHalo[0][view];
    mLightHalo[0][view][n].mpHalo = halo;
    mLightHalo[0][view][n].mbOnScreen = 0;
    mLightHalo[0][view][n].mbRequestZSample = 0;
    mLightHalo[0][view][n].mAngle = 0.0f;
    mNumHalo[0][view]++;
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
    GrMan->SetLensFXCallBack(0, 0);
    cLensFxMan::mbDrawSun = 0;
}
#endif

INCLUDE_ASM("visualfx/lensfx", render__10cLensFxMani);
#ifdef SKIP_ASM
void cLensFxMan::render(int ViewID)
{
    ProcessLens(ViewID);
    DrawLens(ViewID);
}
#endif

INCLUDE_ASM("visualfx/lensfx", _drawFrameCallBack__10cLensFxManPv);
#ifdef SKIP_ASM
void cLensFxMan::_drawFrameCallBack(void* data)
{
    static_cast<cLensFxMan*>(data)->SampleLens();
}
#endif

INCLUDE_ASM("visualfx/lensfx", SampleLens__10cLensFxMan);
#ifdef SKIP_ASM
// Samples the Z buffer for the halos that asked. A sample that fails takes the value from the other buffer's entry
// (!buffer), which is past the one declared entry of the arrays: an out-of-range read in the original.
void cLensFxMan::SampleLens()
{
    if (!mbLocked) {
        int bufferId = 0;
        if (cLensFxMan::mbDrawSun) {
            for (int i = 0; i < mNumViews; i++) {
                int prev = !bufferId;
                if (mSunHalo[bufferId][i].mbRequestZSample) {
                    float depth = 0.0f;
                    if (sampleZBuffer(mSunHalo[bufferId][i], depth)) {
                        mSunHalo[bufferId][i].mfOcclude = depth;
                    } else {
                        mSunHalo[bufferId][i].mfOcclude = mSunHalo[prev][i].mfOcclude;
                    }
                }
            }
        }
        for (int v = 0; v < mNumViews; v++) {
            int prev = !bufferId;
            for (int i = 0; i < mNumHalo[bufferId][v]; i++) {
                if (mLightHalo[bufferId][v][i].mbRequestZSample) {
                    float depth = 0.0f;
                    if (sampleZBuffer(mLightHalo[bufferId][v][i], depth)) {
                        mLightHalo[bufferId][v][i].mpHalo->m_fOcclude[v] = depth;
                    } else {
                        mLightHalo[bufferId][v][i].mpHalo->m_fOcclude[v] =
                            mLightHalo[prev][v][i].mpHalo->m_fOcclude[v];
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("visualfx/lensfx", ProcessLens__10cLensFxMani);
#ifdef SKIP_ASM
// Takes the viewport's camera, then projects the view's halos with it.
void cLensFxMan::ProcessLens(int ViewID)
{
    int buffer = 0;
    cGraphicsMan* graphics = GrMan;
    mViewInfo.mViewRect = graphics->GetViewportWindow();
    mViewInfo.mViewMat = graphics->GetView();
    graphics->GetViewportPerspective(mViewInfo.mFOV, mViewInfo.mZNear, mViewInfo.mZFar);
    mSunHalo[buffer][ViewID].Process(mViewInfo, ViewID);
    for (int i = 0; i < mNumHalo[buffer][ViewID]; i++) {
        mLightHalo[buffer][ViewID][i].Process(mViewInfo);
    }
}
#endif

INCLUDE_ASM("visualfx/lensfx", DrawLens__10cLensFxMani);
#ifdef SKIP_ASM
void cLensFxMan::DrawLens(int view)
{
    int buffer = 0;
    if (cLensFxMan::mbDrawSun) {
        mSunHalo[buffer][view].Render(mViewInfo, view);
    }
    beginDrawFrame();
    for (int i = 0; i < mNumHalo[buffer][view]; i++) {
        if (mLightHalo[buffer][view][i].mbOnScreen) {
            mLightHalo[buffer][view][i].Render(view);
        }
    }
    endDrawFrame();
}
#endif

INCLUDE_ASM("visualfx/lensfx", beginDrawFrame__10cLensFxMan);
#ifdef SKIP_ASM
void cLensFxMan::beginDrawFrame()
{
    cGraphicsMan* gm = GrMan;
    gm->PushDrawState();
    gm->SetDefaultDrawState();
    gm->SetDepthMask(GM_ZMASK_ON);
    gm->SetAlphaSort(GM_SORT_TRANSLUCENT, 0);
    gm->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE);
    gm->SetDrawLayer(GM_DRAWLAYER_TRACK_MODELS);
}
#endif

INCLUDE_ASM("visualfx/lensfx", endDrawFrame__10cLensFxMan);
#ifdef SKIP_ASM
// Drops the draw state beginDrawFrame pushed.
void cLensFxMan::endDrawFrame()
{
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int cLensFxMan::mbDrawSun = 1;
#endif
