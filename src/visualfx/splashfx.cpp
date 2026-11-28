#include "common.h"
#include "visualfx/splashfx.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "render/graphicsman.h"
#include "eamath.h"

INCLUDE_ASM("visualfx/splashfx", __5tDrop);
#ifdef SKIP_ASM
tDrop::tDrop()
{
    mActive = false;
}
#endif

INCLUDE_ASM("visualfx/splashfx", init__5tDropG8t2VectorRC8t2Vector);

INCLUDE_ASM("visualfx/splashfx", update__5tDropf);

INCLUDE_ASM("visualfx/splashfx", render__5tDropR8t2Vector);
#ifdef SKIP_ASM
// 76.47%: scheduling differs; see docs/problematic_functions.md.
void tDrop::render(t2Vector& offset)
{
    static t2Vector zero(0.0f, 0.0f);
    static t2Vector one(1.0f, 1.0f);

    float time = mAge / mDeath;
    tARGB colour = mColour;
    colour.A *= 1.0f - time * time;

    cGraphicsMan::TheGraphicsMan->SetTexture(cGraphicsMan::TheGraphicsMan->getEffectTexMap(0x42), 0);

    D_004A5B80->UnknownVirtual79(t4Vector(mPosition + offset, 0.0f, 1.0f), mSize, zero, one, colour, 1,
                                 deg2rad(mRotation + time * mRotationChangeOverLifetime));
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

