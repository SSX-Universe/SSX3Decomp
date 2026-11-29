#include "common.h"
#include "visualfx/splashfx.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "render/graphicsman.h"
#include "eamath.h"
#include "bx/bxutil.h"
#include "visualfx/renderstateman.h"

INCLUDE_ASM("visualfx/splashfx", __5tDrop);
#ifdef SKIP_ASM
tDrop::tDrop()
{
    mActive = false;
}
#endif

INCLUDE_ASM("visualfx/splashfx", init__5tDropG8t2VectorRC8t2Vector);
#ifdef SKIP_ASM
// A new drop at position with a random size (no larger than maxSize), life, rotation and tint.
void tDrop::init(t2Vector position, const t2Vector& maxSize)
{
    float sizeX = FXRand(cSplashToggles::DropMinSize(), maxSize.x);
    float sizeY = bracket(cSplashToggles::DropMinSize(),
                     sizeX + FXRand(-cSplashToggles::DropMaxWidthHeightDifference(),
                                     cSplashToggles::DropMaxWidthHeightDifference()),
                     maxSize.y);
    mAge = 0.0f;
    mDeath = FXRand(cSplashToggles::DropMinLifeSpan(), cSplashToggles::DropMaxLifeSpan());
    mActive = true;
    mSize = t2Vector(sizeX, sizeY);
    mPosition = position;
    mVelocity = t2Vector::Zero;
    mRotation = FXRand(360.0f);
    mRotationChangeOverLifetime =
        FXRand(-cSplashToggles::DropMaxRotationChange(), cSplashToggles::DropMaxRotationChange());
    float blend = FXRand(1.0f);
    mColour = cSplashToggles::DropTintMin() * (1.0f - blend) + cSplashToggles::DropTintMax() * blend;
}
#endif

INCLUDE_ASM("visualfx/splashfx", update__5tDropf);

INCLUDE_ASM("visualfx/splashfx", render__5tDropR8t2Vector);
#ifdef SKIP_ASM
// 71.87% under -fforce-addr (76.47% before): scheduling differs; see docs/problematic_functions.md.
void tDrop::render(t2Vector& offset)
{
    static t2Vector zero(0.0f, 0.0f);
    static t2Vector one(1.0f, 1.0f);

    float time = mAge / mDeath;
    float rotation = mRotation + time * mRotationChangeOverLifetime;
    tARGB colour = mColour;
    colour.A *= 1.0f - time * time;

    cGraphicsMan::TheGraphicsMan->SetTexture(cGraphicsMan::TheGraphicsMan->getEffectTexMap(0x42), 0);

    D_004A5B80->UnknownVirtual79(t4Vector(mPosition + offset, 0.0f, 1.0f), mSize, zero, one, colour, 1, deg2rad(rotation));
}
#endif

INCLUDE_ASM("visualfx/splashfx", __8tCrystal);
#ifdef SKIP_ASM
tCrystal::tCrystal()
{
    mActive = false;
}
#endif

INCLUDE_ASM("visualfx/splashfx", init__8tCrystalG8t2Vectori);
#ifdef SKIP_ASM
// 98.34%, see docs/problematic_functions.md: one register copy after bracket() differs.
// Starts an ice crystal at the position with a random size (smaller for each crystal already in its group), life,
// tint and spin.
void tCrystal::init(t2Vector position, int index)
{
    float sizeX = FXRand(cSplashToggles::CrystalMinSize(), cSplashToggles::CrystalMaxSize());
    float sizeY = bracket(cSplashToggles::CrystalMinSize(),
                          sizeX + FXRand(-cSplashToggles::CrystalMaxWidthHeightDifference(),
                                         cSplashToggles::CrystalMaxWidthHeightDifference()),
                          cSplashToggles::CrystalMaxSize());
    for (int i = 0; i < index; i++) {
        sizeX *= 0.7f;
        sizeY *= 0.7f;
    }
    mAge = 0.0f;
    mDeath = FXRand(cSplashToggles::CrystalMinLifeSpan(), cSplashToggles::CrystalMaxLifeSpan());
    mActive = true;
    mSize = t2Vector(sizeX, sizeY);
    mPosition = position;
    mVelocity = t2Vector::Zero;
    float blend = FXRand(1.0f);
    mColour = cSplashToggles::CrystalTintMin() * (1.0f - blend) + cSplashToggles::CrystalTintMax() * blend;
    mRotation = FXRand(360.0f);
    mRotationChangeOverLifetime =
        FXRand(-cSplashToggles::CrystalMaxRotationChange(), cSplashToggles::CrystalMaxRotationChange());
    mNumSpawned = 0;
    mSmallMovementTimeLeft = 0.0f;
    mSmallMovementX = 0.0f;
    mSmallMovementY = 0.0f;
}
#endif

INCLUDE_ASM("visualfx/splashfx", update__8tCrystalf);

INCLUDE_ASM("visualfx/splashfx", render__8tCrystalR8t2Vector);

INCLUDE_ASM("visualfx/splashfx", __14cSplashManagerii);
#ifdef SKIP_ASM
cSplashManager::cSplashManager(const int id, int viewIndex)
    : cObjNode(id)
    , mViewIndex(viewIndex)
    , mNumActiveDrops(0)
    , mNumActiveCrystals(0)
{
    mLastCameraPositionValid = false;
    mLastCameraPosition.x = 0.0f;
    mLastCameraPosition.y = 0.0f;
    mLastCameraPosition.z = 0.0f;
    mLastCameraPosition.w = 1.0f;
    mLastCameraSpeed = 0.0f;
    mNumSplashesToAdd = 0.0f;
    reset();
}
#endif

INCLUDE_ASM("visualfx/splashfx", _$_14cSplashManager);
#ifdef SKIP_ASM
cSplashManager::~cSplashManager()
{
}
#endif

INCLUDE_ASM("visualfx/splashfx", AddCrystal__14cSplashManagerRC8t2Vectori);
#ifdef SKIP_ASM
// Adds up to count crystals scattered around the position, while there is room.
void cSplashManager::AddCrystal(const t2Vector& position, int count)
{
    for (int i = 0; i < count; i++) {
        if (mNumActiveCrystals < cSplashToggles::NumIceCrystals()) {
            t2Vector offset(FXRand(-cSplashToggles::CrystalGroupSpacingX(), cSplashToggles::CrystalGroupSpacingX()),
                            FXRand(-cSplashToggles::CrystalGroupSpacingY(), cSplashToggles::CrystalGroupSpacingY()));
            mCrystalList[mNumActiveCrystals].init(position + offset, i);
            mNumActiveCrystals++;
        }
    }
}
#endif

INCLUDE_ASM("visualfx/splashfx", AddDrop__14cSplashManagerRC8t2VectorT1);
#ifdef SKIP_ASM
void cSplashManager::AddDrop(const t2Vector& position, const t2Vector& velocity)
{
    if (mNumActiveDrops < cSplashToggles::NumDrops()) {
        mDropList[mNumActiveDrops].init(position, velocity);
        mNumActiveDrops++;
    }
}
#endif

INCLUDE_ASM("visualfx/splashfx", AddSplashes__14cSplashManager);
#ifdef SKIP_ASM
void cSplashManager::AddSplashes()
{
    int count = static_cast<int>(mNumSplashesToAdd);
    mNumSplashesToAdd -= count;
    while (count > 0) {
        t2Vector position(FXRand(640.0f), FXRand(480.0f));
        if (FXRand(1.0f) < cSplashToggles::PercentageIceCrystal()) {
            int grouping = cSplashToggles::IceCrystalMinGrouping() +
                           BXrand() % (cSplashToggles::IceCrystalMaxGrouping() - cSplashToggles::IceCrystalMinGrouping());
            if (grouping <= 0) {
                grouping = 1;
            }
            AddCrystal(position, grouping);
            count -= grouping;
        } else {
            t2Vector size(cSplashToggles::DropMaxSize(), cSplashToggles::DropMaxSize());
            AddDrop(position, size);
            count--;
        }
    }
}
#endif

INCLUDE_ASM("visualfx/splashfx", reset__14cSplashManager);
#ifdef SKIP_ASM
// Clears all drops and crystals and forgets the last camera position and snowfall.
void cSplashManager::reset()
{
    mLastCameraPositionValid = false;
    mNumSplashesToAdd = 0.0f;
    mNumActiveDrops = 0;
    mNumActiveCrystals = 0;
    mLastSnowfallIntensity = 0.0f;
}
#endif

INCLUDE_ASM("visualfx/splashfx", update__14cSplashManager);

INCLUDE_ASM("visualfx/splashfx", render__14cSplashManager);
#ifdef SKIP_ASM
// Draws the view's drops and ice crystals over the screen, offset by the viewport's corner.
void cSplashManager::render()
{
    if (cSplashToggles::m_Enable && cSplashToggles::m_Render
        && mViewIndex == SSXApp->getGame()->getCurrentRenderViewNum()) {
        if (cRenderStateMan::isIndoor()) {
            reset();
        } else {
            cGraphicsMan* graphics = cGraphicsMan::TheGraphicsMan;
            int i;
            graphics->PushViewport();
            tRect window = graphics->GetViewportWindow();
            t2Vector offset(window.X, window.Y);
            graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, true, false);
            graphics->PushView();
            graphics->SetView(t4Matrix::Identity);
            graphics->PushDrawState();
            graphics->SetDefaultDrawState();
            graphics->SetDrawLayer(8);
            graphics->SetPixelTest(2, 0, 0);
            graphics->SetAlphaSort(0, 0);
            graphics->SetDepthMask(1);
            for (i = 0; i < mNumActiveDrops; i++) {
                mDropList[i].render(offset);
            }
            for (i = 0; i < mNumActiveCrystals; i++) {
                mCrystalList[i].render(offset);
            }
            graphics->PopDrawState();
            graphics->PopView();
            graphics->PopViewport();
        }
    }
}
#endif

INCLUDE_ASM("visualfx/splashfx", func_002F4118);

INCLUDE_ASM("visualfx/splashfx", CameraSnapped__14cSplashManagerP7cCamera);
#ifdef SKIP_ASM
// Clears the splashes of every view that shows the camera that snapped.
void cSplashManager::CameraSnapped(cCamera* camera)
{
    for (unsigned int i = 0; i < SSXApp->getGame()->getNumGameView(); i++) {
        if (camera == SSXApp->getGame()->getGameView(i)) {
            if (SSXApp->getGame()->getSplashManager(i)) {
                SSXApp->getGame()->getSplashManager(i)->reset();
            }
        }
    }
}
#endif

INCLUDE_ASM("visualfx/splashfx", func_002F4260);

