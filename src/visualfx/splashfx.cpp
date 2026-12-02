#include "common.h"
#include "visualfx/splashfx.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "camera/camera.h"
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

#ifdef SKIP_ASM
// Stands for the reference-returning t2vect::x()/y() of the PSP build: a write through it may change the random
// stream's state, as retail's reloads show.
static inline float& component(float& value) { return value; }
#endif

INCLUDE_ASM("visualfx/splashfx", update__5tDropf);
#ifdef SKIP_ASM
// 99.46%, see docs/problematic_functions.md.
// Ages the drop, jiggles and grows it, pushes it from the screen point when the camera moves fast enough (speed
// in km/h), moves it, and kills it once it is old or off the screen.
void tDrop::update(float speed)
{
    mAge += 1.0f / 60.0f;
    component(mVelocity.x) += FXRand(cSplashToggles::DropMinVelocityJiggleX(), cSplashToggles::DropMaxVelocityJiggleX());
    component(mVelocity.y) += FXRand(cSplashToggles::DropMinVelocityJiggleY(), cSplashToggles::DropMaxVelocityJiggleY());

    t2Vector direction = !(mPosition - D_004A55B8);
    float push = bracket(0.0f,
                         (speed - cSplashToggles::MinVelocityForPushoff()) /
                             (120.0f - cSplashToggles::MinVelocityForPushoff()),
                         1.0f);
    mVelocity += direction * push * FXRand(cSplashToggles::DropMinPushOffSpeed(), cSplashToggles::DropMaxPushOffSpeed());

    component(mSize.x) += FXRand(cSplashToggles::DropMinSizeGrowth(), cSplashToggles::DropMaxSizeGrowth());
    component(mSize.y) += FXRand(cSplashToggles::DropMinSizeGrowth(), cSplashToggles::DropMaxSizeGrowth());

    if (~mVelocity > cSplashToggles::DropMaxVelocity()) {
        mVelocity = cSplashToggles::DropMaxVelocity() * !mVelocity;
    }

    float moveX = FXRand(component(mVelocity.x) * cSplashToggles::DropMinVelocityUsage(),
                         component(mVelocity.x) * cSplashToggles::DropMaxVelocityUsage());
    float moveY = FXRand(component(mVelocity.y) * cSplashToggles::DropMinVelocityUsage(),
                         component(mVelocity.y) * cSplashToggles::DropMaxVelocityUsage());
    mPosition += t2Vector(moveX, moveY);

    if (mAge >= mDeath || mPosition.x + mSize.x <= 0.0f || mPosition.x - mSize.x >= 640.0f ||
        mPosition.y + mSize.y <= 0.0f || mPosition.y - mSize.y >= 480.0f) {
        mActive = false;
    }
}
#endif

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
#ifdef SKIP_ASM
// 99.45%, see docs/problematic_functions.md.
// Like tDrop::update, but a crystal drifts by a small movement that is picked again now and then.
void tCrystal::update(float speed)
{
    mAge += 1.0f / 60.0f;
    mSmallMovementTimeLeft -= 1.0f / 60.0f;
    if (mSmallMovementTimeLeft < 0.0f) {
        mSmallMovementTimeLeft =
            FXRand(cSplashToggles::CrystalMinJiggleTime(), cSplashToggles::CrystalMaxJiggleTime());
        mSmallMovementX =
            FXRand(cSplashToggles::CrystalMinVelocityJiggleX(), cSplashToggles::CrystalMaxVelocityJiggleX());
        mSmallMovementY =
            FXRand(cSplashToggles::CrystalMinVelocityJiggleY(), cSplashToggles::CrystalMaxVelocityJiggleY());
    }
    mVelocity.x += mSmallMovementX;
    mVelocity.y += mSmallMovementY;

    t2Vector direction = !(mPosition - D_004A55B8);
    float push = bracket(0.0f,
                         (speed - cSplashToggles::MinVelocityForPushoff()) /
                             (120.0f - cSplashToggles::MinVelocityForPushoff()),
                         1.0f);
    mVelocity += direction * push *
                 FXRand(cSplashToggles::CrystalMinPushOffSpeed(), cSplashToggles::CrystalMaxPushOffSpeed());

    component(mSize.x) +=
        FXRand(cSplashToggles::CrystalMinSizeGrowth(), cSplashToggles::CrystalMaxSizeGrowth());
    component(mSize.y) +=
        FXRand(cSplashToggles::CrystalMinSizeGrowth(), cSplashToggles::CrystalMaxSizeGrowth());

    if (~mVelocity > cSplashToggles::CrystalMaxVelocity()) {
        mVelocity = cSplashToggles::CrystalMaxVelocity() * !mVelocity;
    }

    mPosition += mVelocity;

    if (mAge >= mDeath || mPosition.x + mSize.x <= 0.0f || mPosition.x - mSize.x >= 640.0f ||
        mPosition.y + mSize.y <= 0.0f || mPosition.y - mSize.y >= 480.0f) {
        mActive = false;
    }
}
#endif

INCLUDE_ASM("visualfx/splashfx", render__8tCrystalR8t2Vector);
#ifdef SKIP_ASM
// 85.60%, see docs/problematic_functions.md.
// Draws the crystal as a rotated textured quad at its screen position plus offset, fading out with age.
void tCrystal::render(t2Vector& offset)
{
    static t2Vector zero(0.0f, 0.0f);
    static t2Vector one(1.0f, 1.0f);

    float time = mAge / mDeath;
    tARGB colour = mColour;
    colour.A *= 1.0f - time * time;

    cGraphicsMan::TheGraphicsMan->SetTexture(cGraphicsMan::TheGraphicsMan->getEffectTexMap(0x43), 0);

    float rotation = mRotation + mAge / mDeath * mRotationChangeOverLifetime;
    D_004A5B80->UnknownVirtual79(t4Vector(mPosition + offset, 0.0f, 1.0f), mSize, zero, one, colour, 1,
                                 deg2rad(rotation));
}
#endif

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

#ifdef SKIP_ASM
// frand(count), but with the count read after the random number, as retail does.
static inline float randomBelow(const int& count)
{
    union {
        unsigned int i;
        float f;
    } value;
    value.i = (BXrand() & 0x7FFFFF) | 0x3F800000;
    return (value.f - 1.0f) * count;
}
#endif

INCLUDE_ASM("visualfx/splashfx", update__14cSplashManager);
#ifdef SKIP_ASM
// 96.42%, see docs/problematic_functions.md.
// Measures the view camera's speed (km/h), clears the screen when it jumps, adds the queued splashes, and moves
// the drops and crystals. Now and then one random crystal sheds a drop.
void cSplashManager::update()
{
    if (cSplashToggles::m_Enable && mViewIndex < SSXApp->getGame()->getNumGameView()) {
        t4Vector position = SSXApp->getGame()->getGameView(mViewIndex)->getPosition();
        if (mLastCameraPositionValid) {
            float distancePerSecond = ~(position - mLastCameraPosition) * (1.0f / (1.0f / 60.0f));
            mLastCameraSpeed = distancePerSecond * 0.036f;
        } else {
            mLastCameraSpeed = 0.0f;
            mLastCameraPositionValid = true;
        }
        if (mLastCameraSpeed > 1000.0f) {
            reset();
            mLastCameraSpeed = 0.0f;
        }
        mLastCameraPosition = position;
        AddSplashes();

        for (int i = 0; i < mNumActiveDrops;) {
            mDropList[i].update(mLastCameraSpeed);
            if (mDropList[i].active()) {
                i++;
            } else {
                mDropList[i] = mDropList[mNumActiveDrops - 1];
                mNumActiveDrops--;
            }
        }

        int spawnIndex = -1;
        if (randomBelow(mNumActiveCrystals) / cSplashToggles::NumIceCrystals() <
                cSplashToggles::PercentageIceCrystalSpawnChance() &&
            mNumActiveCrystals > 0) {
            spawnIndex = BXrand() % mNumActiveCrystals;
        }

        for (int j = 0; j < mNumActiveCrystals;) {
            mCrystalList[j].update(mLastCameraSpeed);
            if (mCrystalList[j].active()) {
                if (spawnIndex == j && mCrystalList[j].mNumSpawned < cSplashToggles::MaxSpawnPerCrystal()) {
                    mCrystalList[j].mNumSpawned++;
                    t2Vector size = mCrystalList[j].mSize * 0.6f;
                    if (size.x > cSplashToggles::DropMinSize() && size.y > cSplashToggles::DropMinSize()) {
                        AddDrop(mCrystalList[j].mPosition, size);
                    }
                }
                j++;
            } else {
                mCrystalList[j] = mCrystalList[mNumActiveCrystals - 1];
                mNumActiveCrystals--;
            }
        }
    }
}
#endif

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

INCLUDE_ASM("visualfx/splashfx", ReportImpact__14cSplashManagerRC8t4Vectorf);
#ifdef SKIP_ASM
// Passes an impact on to every view's splash manager.
void cSplashManager::ReportImpact(const t4Vector& position, float speed)
{
    for (unsigned int i = 0; i < SSXApp->getGame()->getNumGameView(); i++) {
        SSXApp->getGame()->getSplashManager(i)->ReportImpactLocal(speed, position);
    }
}
#endif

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

INCLUDE_ASM("visualfx/splashfx", ReportImpactLocal__14cSplashManagerfRC8t4Vector);
#ifdef SKIP_ASM
// 95.48%, see docs/problematic_functions.md: retail loads the 0.0f after the vector subtraction.
// Queues splashes for an impact near the camera while it snows hard enough: more for a nearer and faster one.
void cSplashManager::ReportImpactLocal(float speed, const t4Vector& position)
{
    float lo = 0.0f, hi = 1.0f;
    float nearness = hi - ~(mLastCameraPosition - position) / cSplashToggles::FarthestImpactDistance();
    if (nearness > lo && mLastSnowfallIntensity > cSplashToggles::MinimumSnowfallForImpacts()) {
        float intensity = bracket(lo,
                                  (speed * 0.036f - cSplashToggles::LowestImpactItensity()) /
                                      (120.0f - cSplashToggles::LowestImpactItensity()),
                                  hi);
        mNumSplashesToAdd += nearness * intensity * cSplashToggles::ImpactMultiplier();
    }
}
#endif

INCLUDE_ASM("visualfx/splashfx", ReportSnowfall__14cSplashManagerf);
#ifdef SKIP_ASM
// 81.90%: same result; retail stores mLastSnowfallIntensity before the first load. See
// docs/problematic_functions.md.
// Heavier snow and a faster camera queue more splashes.
void cSplashManager::ReportSnowfall(float intensity)
{
    mLastSnowfallIntensity = intensity;
    if (intensity > cSplashToggles::m_LowestSnowfallAmount) {
        mNumSplashesToAdd += intensity * (mLastCameraSpeed + 10.0f) * (cSplashToggles::m_SnowfallMultiplier * (1.0f / 130.0f));
    }
}
#endif

