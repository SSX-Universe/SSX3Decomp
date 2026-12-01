#include "common.h"
#include "visualfx/boardsparkfx.h"
#include "bx/memman.h"
#include "render/particle.h"
#include "object/particlenode.h"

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
    mEmitterData->EndColR = 0.2156f;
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
    mSparkDrawState.depthMaskMode(1);
    mSparkDrawState.depthTestMode(0);
    mSparkDrawState.alphaTestMode(0);
    mSparkDrawState.alphaTestRef(0);
    mSparkDrawState.alphaSortMode(2);
    mSparkDrawState.setDrawLayer(7);
    mSparkDrawState.blendMode(7);
    mSparkDrawState.m_textureState.m_texid[0] = cGraphicsMan::TheGraphicsMan->getEffectTexMap(0x16);
    mSparkFlashDrawState = sDrawState::s_defaultDrawState;
    mSparkFlashDrawState.depthMaskMode(1);
    mSparkFlashDrawState.depthTestMode(0);
    mSparkFlashDrawState.alphaTestMode(0);
    mSparkFlashDrawState.alphaTestRef(9);
    mSparkFlashDrawState.alphaSortMode(2);
    mSparkFlashDrawState.setDrawLayer(7);
    mSparkFlashDrawState.blendMode(7);
    mSparkFlashDrawState.m_textureState.m_texid[0] = cGraphicsMan::TheGraphicsMan->getEffectTexMap(0x16);
    mSparkFlashDrawState.textureClampMode(3);
}
#endif

INCLUDE_ASM("visualfx/boardsparkfx", update__13cBoardSparkFX);

INCLUDE_ASM("visualfx/boardsparkfx", render__13cBoardSparkFX);
#ifdef SKIP_ASM
void cBoardSparkFX::render()
{
    if (mEmitter->getEnabledCount() > 0) {
        mEmitter->render(static_cast<eGMDrawLayer>(7));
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
            D_004A5B80->DrawSprite(mFlashPositions[i], size, uv0, uv1, colour);
        }
        cGraphicsMan::TheGraphicsMan->PopDrawState();
    }
}
#endif

