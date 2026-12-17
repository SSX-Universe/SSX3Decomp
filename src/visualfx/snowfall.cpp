#include "common.h"
#include "visualfx/snowfall.h"
#include "bx/memman.h"
#include "bx/appman.h"
#include "eamath.h"
#include "bx/bxutil.h"
#include "ai/ai.h"
#include "camera/camera.h"
#include "render/graphicsman.h"
#include "render/rendertoggles.h"
#include "visualfx/splashfx.h"
#include "visualfx/renderstateman.h"
#include "render/snowfalltoggles.h"
#include "main/game.h"
#include "main/ssxapp.h"

#ifdef SKIP_ASM
// Wraps x back into [-range/2, range/2] by keeping its remainder modulo range.
inline void BringIntoRange(float& num, float range)
{
    if (num > range * 0.5f) {
        float q = num / range;
        q -= static_cast<float>(static_cast<int>(q));
        num = q * range - range;
    } else if (num < -(range * 0.5f)) {
        float q = num / range;
        q -= static_cast<float>(static_cast<int>(q));
        num = q * range + range;
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", __8cSnowBoxi12eSnowBoxTypeffff);
#ifdef SKIP_ASM
cSnowBox::cSnowBox(int viewNum, eSnowBoxType snowBoxType, float boxScale, float flakeSize, float opacity, float gravity)
    : mNumFlakes(0), mWindScale(0.0f), mOffset(0.0f, 0.0f, 0.0f, 1.0f), mWindNext(0.0f, 0.0f, 0.0f, 0.0f),
      mWindLast(0.0f, 0.0f, 0.0f, 0.0f), mCurrentTimeToWindChange(0.0f), mTotalTimeToWindChange(0.0f),
      mColourR(1.0f), mColourG(1.0f), mColourB(1.0f)
{
    mViewNum = viewNum;
    mSnowBoxType = snowBoxType;
    mBoxScale = boxScale;
    mFlakeSize = flakeSize;
    mOpacity = opacity;
    mGravity = gravity;
    mResetWind = true;
    mRandSeed = BXrand();
    mRandSeed2 = BXrand();
    mRandSeed3 = BXrand();
    mBoxMatrix = t4Matrix::Identity;
    mBoxMatrix = mBoxMatrix.scale(t4Vector(mBoxScale, mBoxScale, mBoxScale, 1.0f));
    mOffset = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("visualfx/snowfall", resetWind__8cSnowBox);
#ifdef SKIP_ASM
void cSnowBox::resetWind()
{
    mTotalTimeToWindChange = 0.0f;
    mResetWind = true;
    mCurrentTimeToWindChange = 0.0f;
}
#endif

INCLUDE_ASM("visualfx/snowfall", _$_8cSnowBox);
#ifdef SKIP_ASM
cSnowBox::~cSnowBox()
{
}
#endif

INCLUDE_ASM("visualfx/snowfall", update__8cSnowBoxRC31tWorldPainterSnowfallParameters);
#ifdef SKIP_ASM
void cSnowBox::update(const tWorldPainterSnowfallParameters& params)
{
    switch (mSnowBoxType) {
    case eSnowBoxFlake:
        mOpacity = params.mFlakeColourA;
        mColourR = params.mFlakeColourR;
        mColourG = params.mFlakeColourG;
        mColourB = params.mFlakeColourB;
        mNumFlakes = static_cast<int>(params.mFlakeRatio * 500.0f);
        mWindScale = params.mFlakeWindRatio * 500.0f;
        mFlakeSize = params.mFlakeSize;
        break;
    case eSnowBoxFluff:
        mOpacity = params.mFluffColourA;
        mColourR = params.mFluffColourR;
        mColourG = params.mFluffColourG;
        mColourB = params.mFluffColourB;
        mNumFlakes = static_cast<int>(params.mFluffRatio * 6.0f);
        mWindScale = params.mFluffWindRatio * 250.0f;
        break;
    }
    float timeDiff = 1.0f / static_cast<float>(cAppMan::TheAppMan->TimerHz);
    mCurrentTimeToWindChange -= timeDiff;
    if (mCurrentTimeToWindChange < 0.0f) {
        mWindLast = mWindNext;
        float windSin;
        float windCos;
        cSinCosTable::sincos(deg2rad(params.mWindRotation), windSin, windCos);
        t4Vector windBase(mWindScale * windCos, mWindScale * windSin, 0.0f, 0.0f);
        mWindNext = t4Vector(windBase.Vector.X * (1.0f - params.mSnowFlurries) + params.mSnowFlurries * FXRand(-mWindScale, mWindScale),
                             windBase.Vector.Y * (1.0f - params.mSnowFlurries) + params.mSnowFlurries * FXRand(-mWindScale, mWindScale),
                             params.mSnowFlurries * FXRand(-mWindScale, mWindScale), 0.0f);
        mCurrentTimeToWindChange = mTotalTimeToWindChange = FXRand(1.0f, 5.0f);
        if (mResetWind) {
            mWindLast = mWindNext;
            mResetWind = false;
        }
    }
    float windBlend = mCurrentTimeToWindChange / mTotalTimeToWindChange;
    mOffset += (mWindNext * (1.0f - windBlend) + mWindLast * windBlend) * timeDiff;
    mOffset += t4Vector::ZAxis * (mGravity * params.mGravityMultiplier * timeDiff);
    float x = mOffset.Vector.X;
    float y = mOffset.Vector.Y;
    float z = mOffset.Vector.Z;
    BringIntoRange(x, mBoxScale);
    BringIntoRange(y, mBoxScale);
    BringIntoRange(z, mBoxScale);
    mOffset = t4Vector(x, y, z, 1.0f);
}
#endif

INCLUDE_ASM("visualfx/snowfall", updateForCameraPosition__8cSnowBoxRC8t4Vector);
#ifdef SKIP_ASM
void cSnowBox::updateForCameraPosition(const t4Vector& cameraDifference)
{
    mOffset -= cameraDifference;
    float x = mOffset.Vector.X;
    float y = mOffset.Vector.Y;
    float z = mOffset.Vector.Z;
    BringIntoRange(x, mBoxScale);
    BringIntoRange(y, mBoxScale);
    BringIntoRange(z, mBoxScale);
    mOffset = t4Vector(x, y, z, 1.0f);
}
#endif

INCLUDE_ASM("visualfx/snowfall", render__8cSnowBoxR8t4Matrixfff);
#ifdef SKIP_ASM
// Draws the box's flakes in the cell from (minX, minY, minZ) to one unit beyond, in box units: the particle offset is
// the box offset over the box size, moved by a whole box towards the cell and then centred.
// a -= b on VU0 with a "memory" clobber, so later loads stay after the store (retail loads the box type after
// it; operator-= has no clobber). No PSP counterpart; retail needs it to match (bulletin 388).
static inline void cSnowBox_subtractInPlace(t4Vector& a, const t4Vector& b)
{
    asm("lqc2 $vf3, %1\n"
        "lqc2 $vf4, %2\n"
        "vsub.xyzw $vf5, $vf3, $vf4\n"
        "sqc2 $vf5, %0"
        : "=m"(a)
        : "o"(a), "o"(b)
        : "memory");
}

void cSnowBox::render(t4Matrix& snowMatrix, float minX, float minY, float minZ)
{
    if (mNumFlakes == 0)
        return;
    float maxX = minX + 1.0f;
    float maxY = minY + 1.0f;
    float maxZ = minZ + 1.0f;
    tSnowBoxData data;
    data.mSnowBoxToWorldMatrix = mBoxMatrix * snowMatrix;
    t4Vector temp = mOffset / mBoxScale;
    data.mParticleOffset = temp;
    float red = mColourR * 128.0f;
    float green = mColourG * 128.0f;
    float blue = mColourB * 128.0f;
    float alpha = mOpacity * 128.0f;
    // The colour is built in the same temporary; this statement order gives retail's store order.
    temp.Vector.Y = green;
    data.mNumFlakes = mNumFlakes;
    data.mRandSeed = mRandSeed;
    data.mRandSeed2 = mRandSeed2;
    data.mRandSeed3 = mRandSeed3;
    data.mFlakeSize = mFlakeSize;
    data.mBoxScale = mBoxScale;
    temp.Vector.X = red;
    temp.Vector.Z = blue;
    data.mMinX = minX;
    data.mMinY = minY;
    data.mMinZ = minZ;
    data.mMaxX = maxX;
    data.mMaxY = maxY;
    data.mMaxZ = maxZ;
    temp.Vector.W = alpha;
    data.mColour = temp;
    if (data.mParticleOffset.Vector.X < minX + -0.5f)
        data.mParticleOffset += t4Vector::XAxis;
    if (data.mParticleOffset.Vector.X > maxX + 0.5f)
        data.mParticleOffset -= t4Vector::XAxis;
    if (data.mParticleOffset.Vector.Y < minY + -0.5f)
        data.mParticleOffset += t4Vector::YAxis;
    if (data.mParticleOffset.Vector.Y > maxY + 0.5f)
        data.mParticleOffset -= t4Vector::YAxis;
    if (data.mParticleOffset.Vector.Z < minZ + -0.5f)
        data.mParticleOffset += t4Vector::ZAxis;
    if (data.mParticleOffset.Vector.Z > maxZ + 0.5f)
        data.mParticleOffset -= t4Vector::ZAxis;
    temp.Vector.X = 1.5f;
    temp.Vector.Y = 1.5f;
    temp.Vector.Z = 1.5f;
    temp.Vector.W = 0.0f;
    cSnowBox_subtractInPlace(data.mParticleOffset, temp);
    switch (mSnowBoxType) {
    case eSnowBoxFlake:
        cGraphicsMan::TheGraphicsMan->RenderSnowBoxFlakes(data);
        break;
    case eSnowBoxFluff:
        cGraphicsMan::TheGraphicsMan->RenderSnowBoxFluffs(data);
        break;
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", __9cSnowFalli);
#ifdef SKIP_ASM
// Six boxes of snow per view: four of flakes at three scales and two of fluff; the second view's only when two
// players are allocated.
cSnowFall::cSnowFall(const int bucket) : cObjNode(bucket)
{
    cMemMan::validate();
    for (int i = 0; i < 12; i++) {
        mSnowBoxes[i] = 0;
    }
    for (int i = 0; i < 2; i++) {
        mLastCameraPosition[i] = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    }
    mSnowBoxes[0] = new ("SnowBox", 0, 0) cSnowBox(0, eSnowBoxFlake, 1500.0f, 3.0f, 1.0f, -200.0f);
    mSnowBoxes[1] = new ("SnowBox", 0, 0) cSnowBox(0, eSnowBoxFlake, 1500.0f, 3.0f, 1.0f, -200.0f);
    mSnowBoxes[2] = new ("SnowBox", 0, 0) cSnowBox(0, eSnowBoxFlake, 2000.0f, 3.0f, 1.0f, -200.0f);
    mSnowBoxes[3] = new ("SnowBox", 0, 0) cSnowBox(0, eSnowBoxFlake, 3000.0f, 3.0f, 1.0f, -200.0f);
    mSnowBoxes[4] = new ("SnowBox", 0, 0) cSnowBox(0, eSnowBoxFluff, 2000.0f, 600.0f, 0.06f, -100.0f);
    mSnowBoxes[5] = new ("SnowBox", 0, 0) cSnowBox(0, eSnowBoxFluff, 2000.0f, 600.0f, 0.06f, -100.0f);
    if (SSXApp->Game->AI->NumberOfPlayersAllocated >= 2) {
        mSnowBoxes[6] = new ("SnowBox", 0, 0) cSnowBox(1, eSnowBoxFlake, 1500.0f, 3.0f, 1.0f, -200.0f);
        mSnowBoxes[7] = new ("SnowBox", 0, 0) cSnowBox(1, eSnowBoxFlake, 1500.0f, 3.0f, 1.0f, -200.0f);
        mSnowBoxes[8] = new ("SnowBox", 0, 0) cSnowBox(1, eSnowBoxFlake, 2000.0f, 3.0f, 1.0f, -200.0f);
        mSnowBoxes[9] = new ("SnowBox", 0, 0) cSnowBox(1, eSnowBoxFlake, 3000.0f, 3.0f, 1.0f, -200.0f);
        mSnowBoxes[10] = new ("SnowBox", 0, 0) cSnowBox(1, eSnowBoxFluff, 2000.0f, 600.0f, 0.06f, -100.0f);
        mSnowBoxes[11] = new ("SnowBox", 0, 0) cSnowBox(1, eSnowBoxFluff, 2000.0f, 600.0f, 0.06f, -100.0f);
    }
    cMemMan::validate();
}
#endif

INCLUDE_ASM("visualfx/snowfall", _$_9cSnowFall);
#ifdef SKIP_ASM
cSnowFall::~cSnowFall()
{
    cMemMan::validate();
    for (int i = 0; i < 12; i++)
    {
        if (mSnowBoxes[i])
        {
            delete mSnowBoxes[i];
        }
    }
    cMemMan::validate();
}
#endif

INCLUDE_ASM("visualfx/snowfall", update__9cSnowFall);
#ifdef SKIP_ASM
// Reads each view's snowfall settings (the debug toggles when their test is on, else the render state of the
// view's camera), reports the snow to the view's splashes and updates every box with its view's settings.
void cSnowFall::update()
{
    tWorldPainterSnowfallParameters params[2];
    for (unsigned int view = 0; view < SSXApp->Game->ViewMan->getNumView(); view++) {
        if (cSnowfallToggles::EnableTest()) {
            params[view].mFlakeRatio = cSnowfallToggles::TestSnowIntensity();
            params[view].mFlakeWindRatio = cSnowfallToggles::TestWindIntensity();
            params[view].mFluffRatio = cSnowfallToggles::SnowFluffItensity();
            params[view].mFluffWindRatio = cSnowfallToggles::SnowFluffWindIntensity();
            params[view].mFlakeSize = cSnowfallToggles::TestFlakeSize();
            params[view].mWindRotation = cSnowfallToggles::TestWindRotation();
            params[view].mSnowFlurries = cSnowfallToggles::TestSnowFlurries();
            params[view].mGravityMultiplier = cSnowfallToggles::SnowGravityMultiplier();
            params[view].mFlakeColourA = cSnowfallToggles::SnowFlakeColour().A;
            params[view].mFlakeColourR = cSnowfallToggles::SnowFlakeColour().R;
            params[view].mFlakeColourG = cSnowfallToggles::SnowFlakeColour().G;
            params[view].mFlakeColourB = cSnowfallToggles::SnowFlakeColour().B;
            params[view].mFluffColourA = cSnowfallToggles::SnowFluffColour().A;
            params[view].mFluffColourR = cSnowfallToggles::SnowFluffColour().R;
            params[view].mFluffColourG = cSnowfallToggles::SnowFluffColour().G;
            params[view].mFluffColourB = cSnowfallToggles::SnowFluffColour().B;
        } else {
            eRenderStateQueryId id = view == 0 ? eRSCamera0 : eRSCamera1;
            params[view].mFlakeRatio = cRenderStateMan::SnowIntensity(id);
            params[view].mFlakeWindRatio = cRenderStateMan::WindIntensity(id);
            params[view].mFluffRatio = cRenderStateMan::SnowFluffItensity(id);
            params[view].mFluffWindRatio = cRenderStateMan::SnowFluffWindIntensity(id);
            params[view].mFlakeSize = cRenderStateMan::FlakeSize(id);
            params[view].mWindRotation = cRenderStateMan::WindRotation(id);
            params[view].mSnowFlurries = cRenderStateMan::SnowFlurries(id);
            params[view].mGravityMultiplier = cRenderStateMan::SnowGravityMultiplier(id);
            params[view].mFlakeColourA = cRenderStateMan::SnowFlakeColourA(id);
            params[view].mFlakeColourR = cRenderStateMan::SnowFlakeColourR(id);
            params[view].mFlakeColourG = cRenderStateMan::SnowFlakeColourG(id);
            params[view].mFlakeColourB = cRenderStateMan::SnowFlakeColourB(id);
            params[view].mFluffColourA = cRenderStateMan::SnowFluffColourA(id);
            params[view].mFluffColourR = cRenderStateMan::SnowFluffColourR(id);
            params[view].mFluffColourG = cRenderStateMan::SnowFluffColourG(id);
            params[view].mFluffColourB = cRenderStateMan::SnowFluffColourB(id);
        }
        SSXApp->Game->getSplashManager(view)->ReportSnowfall(params[view].mFlakeRatio);
    }
    for (int i = 0; i < 12; i++) {
        if (mSnowBoxes[i]) {
            mSnowBoxes[i]->update(params[mSnowBoxes[i]->mViewNum]);
        }
    }
}
#endif

INCLUDE_ASM("visualfx/snowfall", render__9cSnowFall);
#ifdef SKIP_ASM
// Draws the current view's boxes: moves them by how far the camera went since last frame, then renders them in
// the view with the snow texture (additive when the toggle asks for it).
void cSnowFall::render()
{
    if (cRenderToggles::DisableSnowFall()) {
        return;
    }
    cGameViewMan* views = SSXApp->Game->ViewMan;
    unsigned int view = views->getCurrentViewNum();
    t4Vector cameraPos = views->getCurrentView()->Pose.P;
    t4Vector moved = cameraPos - mLastCameraPosition[view];
    mLastCameraPosition[view] = cameraPos;

    cGraphicsMan* graphics = GrMan;
    graphics->PushDrawState();
    graphics->SetDefaultDrawState();
    graphics->SetDepthMask(GM_ZMASK_ON);
    graphics->SetDrawLayer(7);
    if (cSnowfallToggles::TestAdditive()) {
        graphics->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE);
    } else {
        graphics->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    }
    graphics->SetAlphaSort(GM_SORT_TRANSLUCENT, 0);
    graphics->SetTexture(graphics->getEffectTexMap(8), 0);
    t4Matrix viewMatrix = graphics->GetView();
    viewMatrix.setOffset(t4Vector::Origin);
    t4Vector direction = SSXApp->Game->ViewMan->getCurrentView()->Direction;
    float dx = direction.Vector.X * 0.6f + -0.5f;
    float dy = direction.Vector.Y * 0.6f + -0.5f;
    float dz = direction.Vector.Z * 0.6f + -0.5f;
    for (int i = 0; i < 12; i++) {
        cSnowBox* box = mSnowBoxes[i];
        if (box && box->mViewNum == view) {
            box->updateForCameraPosition(moved);
            mSnowBoxes[i]->render(viewMatrix, dx, dy, dz);
        }
    }
    graphics->PopDrawState();
}
#endif

INCLUDE_ASM("visualfx/snowfall", readFromReplayFrame__9cSnowFallP14cBxReplayFrame);
#ifdef SKIP_ASM
// Despite the name this reads nothing from the frame: it only restarts the wind of every snow box.
void cSnowFall::readFromReplayFrame(cBxReplayFrame*)
{
    for (int i = 0; i < 12; i++) {
        if (mSnowBoxes[i] != 0) {
            mSnowBoxes[i]->resetWind();
        }
    }
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int cSnowfallToggles::m_EnableTest = 0;
float cSnowfallToggles::m_TestSnowIntensity = 0.0f;
float cSnowfallToggles::m_TestWindIntensity = 0.0f;
float cSnowfallToggles::m_TestFlakeSize = 6.0f;
float cSnowfallToggles::m_TestWindRotation = 0.0f;
float cSnowfallToggles::m_TestSnowFlurries = 1.0f;
float cSnowfallToggles::m_SnowGravityMultiplier = 1.0f;
float cSnowfallToggles::m_SnowFluffItensity = 0.0f;
float cSnowfallToggles::m_SnowFluffWindIntensity = 0.0f;
int cSnowfallToggles::m_TestAdditive = 0;
#endif
