#include "common.h"
#include "visualfx/boardsparkfx.h"
#include "bx/memman.h"
#include "render/particle.h"
#include "object/particlenode.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "bx/appman.h"
#include "util/surfprop.h"
#include "util/surfprop.h"
#include "visualfx/renderstateman.h"
#include "visualfx/splashfx.h"
#include "render/powerupfxtoggles.h"
#include "animation/animmodel.h"
#include "confman/cmrender.h"

INCLUDE_ASM("visualfx/boardsparkfx", __13cBoardSparkFXi);
#ifdef SKIP_ASM
cBoardSparkFX::cBoardSparkFX() : mSetupEmitters(1)
{
    mEmitter = new ("mEmitter", 0, 0) cDynamicColourEmitter;
    mEmitterData = new ("mEmitterData", 0, 0) tParticleData;
    mSparkEmitter = new ("Board Spark Emitter", 0, 0) tParticleEmitter;
    mSparkEmitter->randomize();
    mSparkEmitter->init(30, 8, 0.4f, 0.012f, t4Vector(0.0f, 0.0f, -3000.0f, 0.0f), 1.5f);
    mSparkEmitter->setSize(7.5f, 0.0f, 7.5f);
    mSparkEmitter->setLife(0.1f, 0.194f);
    mSparkEmitter->stopMotion();
    mSparkEmitter->setTime(0.0f);
    mEmitterData->NumParticles = 1;
    mEmitterData->NumBlur = 0;
    mEmitterData->Duration = -1.0f;
    mEmitterData->Damp = 1.0f;
    mEmitterData->Size = 6.0f;
    mEmitterData->Life = 4.0f;
    mEmitterData->SizeR = 6.0f;
    mEmitterData->LifeR = 0.0f;
    mEmitterData->BlurStep = 0.0f;
    mEmitterData->OffX = 0.0f;
    mEmitterData->OffY = 0.0f;
    mEmitterData->OffZ = 0.0f;
    mEmitterData->R0X = 0.0f;
    mEmitterData->R0Y = 0.0f;
    mEmitterData->R0Z = 0.0f;
    mEmitterData->R1X = 0.0f;
    mEmitterData->R1Y = 0.0f;
    mEmitterData->R1Z = 0.0f;
    mEmitterData->VelX = 0.0f;
    mEmitterData->VelY = 0.0f;
    mEmitterData->VelZ = 600.0f;
    mEmitterData->R0VX = 200.0f;
    mEmitterData->R0VY = 0.0f;
    mEmitterData->R0VZ = 0.0f;
    mEmitterData->R1VX = 0.0f;
    mEmitterData->R1VY = 200.0f;
    mEmitterData->R1VZ = 0.0f;
    mEmitterData->R2VX = 0.0f;
    mEmitterData->R2VY = 0.0f;
    mEmitterData->R2VZ = 100.0f;
    mEmitterData->ForceX = 0.0f;
    mEmitterData->ForceY = 0.0f;
    mEmitterData->ForceZ = -800.0f;
    mEmitterData->StartColA = 1.0f;
    mEmitterData->StartColR = 1.0f;
    mEmitterData->StartColG = 1.0f;
    mEmitterData->StartColB = 1.0f;
    mEmitterData->EndColA = 0.0f;
    mEmitterData->EndColR = cfm_sav::Render_DynamicSpray_GrindParticlesFX_Render_DynamicSpray_GrindParticlesFX_EndColR;
    mEmitterData->EndColG = 0.18f;
    mEmitterData->EndColB = 0.137f;
    mEmitterData->R0A = 0.0f;
    mEmitterData->R0R = 0.0f;
    mEmitterData->R0G = 0.0f;
    mEmitterData->R0B = 0.0f;
    mEmitterData->R1A = 0.0f;
    mEmitterData->R1R = 0.0f;
    mEmitterData->R1G = 0.0f;
    mEmitterData->R1B = 0.0f;
    mEmitterData->BlendMode = 1;
    mEmitterData->SizeFinal = 6.0f;
    mEmitterData->TextureId = 5;
    mEmitterData->NumFlipTextures = 8;
    mEmitterData->FlipTextureRate = 27.0f;
    mEmitterData->TextureId = 14;
    mEmitter->setupEmitter(mEmitterData, mEmitter->m_emitter.SeedX0);
    mSetupEmitters = 0;
    reset();
}
#endif

INCLUDE_ASM("visualfx/boardsparkfx", _$_13cBoardSparkFX);
#ifdef SKIP_ASM
cBoardSparkFX::~cBoardSparkFX()
{
    delete mEmitter;
    delete mEmitterData;
    delete mSparkEmitter;
}
#endif

INCLUDE_RODATA("visualfx/boardsparkfx", D_00487588);

INCLUDE_RODATA("visualfx/boardsparkfx", D_00487598);

INCLUDE_RODATA("visualfx/boardsparkfx", D_004875A8);

INCLUDE_ASM("visualfx/boardsparkfx", reset__13cBoardSparkFX);
#ifdef SKIP_ASM
void cBoardSparkFX::reset()
{
    mFlashBasePosition = t4Vector::Origin;
    mRenderSparks = 0;
    mRenderSparkFlash = 0;
    mRenderChunks = 0;
    mSparkDrawState = sDrawState::s_defaultDrawState;
    mSparkDrawState.depthMaskMode(GM_ZMASK_ON);
    mSparkDrawState.depthTestMode(GM_DEPTH_GREATER);
    mSparkDrawState.alphaTestMode(GM_ATEST_NONE);
    mSparkDrawState.alphaTestRef(0);
    mSparkDrawState.alphaSortMode(GM_SORT_TRANSLUCENT);
    mSparkDrawState.setDrawLayer(7);
    mSparkDrawState.blendMode(GM_SRCxSRC_ALPHA__DSTxONE);
    mSparkDrawState.m_textureState.m_texid[0] = cGraphicsMan::TheGraphicsMan->getEffectTexMap(0x16);
    mSparkFlashDrawState = sDrawState::s_defaultDrawState;
    mSparkFlashDrawState.depthMaskMode(GM_ZMASK_ON);
    mSparkFlashDrawState.depthTestMode(GM_DEPTH_GREATER);
    mSparkFlashDrawState.alphaTestMode(GM_ATEST_NONE);
    mSparkFlashDrawState.alphaTestRef(9);
    mSparkFlashDrawState.alphaSortMode(GM_SORT_TRANSLUCENT);
    mSparkFlashDrawState.setDrawLayer(7);
    mSparkFlashDrawState.blendMode(GM_SRCxSRC_ALPHA__DSTxONE);
    mSparkFlashDrawState.m_textureState.m_texid[0] = cGraphicsMan::TheGraphicsMan->getEffectTexMap(0x16);
    mSparkFlashDrawState.textureClampMode(GM_CLAMP_CLAMPU_CLAMPV);
}
#endif

INCLUDE_ASM("visualfx/boardsparkfx", update__13cBoardSparkFX);
#ifdef SKIP_ASM
void cBoardSparkFX::update()
{
    const tSurfData* surface = SSXApp->getGame()->getSurfPropCache()->getSurfData(SurfaceType);
    mSparkEmitter->stepContinous(1.0f / cAppMan::getAppMan()->getTimerHz());
    if (mSetupEmitters) {
        mEmitter->setupEmitter(mEmitterData, mEmitter->m_emitter.SeedX0);
        mSetupEmitters = 1;
    }
    mRenderSparks = 0;
    mRenderSparkFlash = 0;
    mRenderChunks = 0;

    bool moving = true;
    float speed = ~Velocity;
    if (!(277.77777f < speed)) {
        moving = false;
    }
    bool grinding = getMotionState() == MS_Railslide;
    if (moving) {
        if (surface->GrindingSparks) {
            mRenderSparks = 1;
            if (grinding) {
                mRenderSparkFlash = 1;
            }
        }
        if ((grinding && surface->GrindingParticles) || SurfaceType == eST_Wood_Surface) {
            mRenderChunks = 1;
        }
    }

    t4Vector position = SurfacePos + Velocity * 0.01f;
    mFlashBasePosition = position;
    if (mRenderChunks) {
        t4Vector colour;
        float intensity = 0.6f;
        if (SurfaceType == eST_Wood_Surface) {
            colour = t4Vector(cfm_sav::Render_DynamicSpray_GrindParticlesFX_Render_DynamicSpray_GrindParticlesFX_EndColR, 0.18f, 0.137f, 1.0f);
            intensity = 0.1f;
        } else {
            tARGB ground = cRenderStateMan::m_state[getAIIndex()].m_colour;
            colour = t4Vector(ground.R, ground.G, ground.B, ground.A);
            colour *= 2.0f;
            colour.Vector.W = 1.0f;
        }
        t4Vector along = Transform.getXAxis() * speed * 0.25f;
        t4Vector velocity = Velocity * 1.2f + along - along * FXRand(2.0f);
        float chance = speed / 1666.6667f * 0.1f < intensity ? speed / 1666.6667f * 0.1f : intensity;
        bool enabled = FXRand(1.0f) < chance;
        mEmitter->update(&position, &velocity, &colour, enabled, 0.016666668f);
    } else {
        mEmitter->update(&position, 0, 0, false, 0.016666668f);
    }

    if (mRenderSparks) {
        // Each axis takes the board matrix afresh (retail forms the address twice) and is held by reference.
        const t4Matrix& sideMat = AnimModel->SkelMatricesScaled[BoardChildSkelIndex];
        const t4Vector& axis0 = sideMat.getZAxis();
        const t4Matrix& frontMat = AnimModel->SkelMatricesScaled[BoardChildSkelIndex];
        const t4Vector& axis1 = frontMat.getXAxis();
        bool lit = false;
        if (cPowerUpFXToggles::SuperUberStateTest() || cPowerUpFXToggles::UberStateTest() || UberStateSec > 0.0f) {
            lit = true;
        }
        if (lit) {
            mSparkEmitter->setColour(t4Vector(255.0f, 0.0f, 255.0f, 153.0f), t4Vector(255.0f, 0.0f, 255.0f, 102.0f),
                                     t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(0.0f, 0.0f, 0.0f, 0.0f), 0.194f);
        } else {
            mSparkEmitter->setColour(t4Vector(77.0f, 77.0f, 255.0f, 153.0f), t4Vector(255.0f, 51.0f, 51.0f, 102.0f),
                                     t4Vector(0.0f, 0.0f, 0.0f, 0.0f), t4Vector(0.0f, 0.0f, 0.0f, 0.0f), 0.194f);
        }
        mSparkEmitter->setVelocity(t4Vector(0.0f, 0.0f, 400.0f, 0.0f), t4Vector(600.0f, 0.0f, 0.0f, 0.0f),
                                   t4Vector(0.0f, 600.0f, 0.0f, 0.0f), t4Vector(0.0f, 0.0f, 600.0f, 0.0f));
        if (grinding) {
            mSparkEmitter->setPlane(position, axis0 * 10.0f, axis1 * 10.0f);
        } else {
            mSparkEmitter->setPlane(position, axis0 * 15.0f, axis1 * 90.0f);
        }
    }

    if (mRenderSparkFlash && 0.7f < FXRand(1.0f)) {
        for (int i = 0; i < 3; i++) {
            mFlashSizes[i] = FXRand(20.0f, 30.0f);
            mFlashPositions[i] =
                mFlashBasePosition + t4Vector(FXRand(-4.0f, 4.0f), FXRand(-4.0f, 4.0f), FXRand(-4.0f, 4.0f), 0.0f);
        }
    } else {
        mRenderSparkFlash = 0;
    }
}
#endif

INCLUDE_ASM("visualfx/boardsparkfx", render__13cBoardSparkFX);
#ifdef SKIP_ASM
void cBoardSparkFX::render()
{
    if (mEmitter->getEnabledCount() > 0) {
        mEmitter->render(GM_DRAWLAYER_TRACK_MODELS);
    }
    if (mRenderSparks) {
        cGraphicsMan::TheGraphicsMan->PushDrawState();
        cGraphicsMan::TheGraphicsMan->SetDrawState(mSparkDrawState);
        cGraphicsMan::TheGraphicsMan->RenderParticleEmitter(*mSparkEmitter);
        cGraphicsMan::TheGraphicsMan->PopDrawState();
    }
    if (mRenderSparkFlash) {
        cGraphicsMan::TheGraphicsMan->PushDrawState();
        cGraphicsMan::TheGraphicsMan->SetDrawState(mSparkFlashDrawState);
        static t2Vector uv0(0.0f, 0.0f);
        static t2Vector uv1(1.0f, 1.0f);
        static tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
        for (int i = 0; i < 3; i++) {
            t2Vector size(mFlashSizes[i], mFlashSizes[i]);
            GrMan->DrawSprite(mFlashPositions[i], size, uv0, uv1, colour);
        }
        cGraphicsMan::TheGraphicsMan->PopDrawState();
    }
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
unsigned int gFXRandSeed = 0x47CCB19;
int cPowerUpFXToggles::m_UberStateTest = 0;
int cPowerUpFXToggles::m_SuperUberStateTest = 0;
#endif
