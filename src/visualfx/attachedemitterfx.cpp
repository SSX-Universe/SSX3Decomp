#include "common.h"
#include "visualfx/attachedemitterfx.h"
#include "bx/memman.h"
#include "ai/rider.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"

tUnknownAttachedEmitterType* D_004A3BB0 = 0;
int D_004A3BB4 = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3BB8[] = "head";
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", __23cAttachedDynamicEmitter);
#ifdef SKIP_ASM
cAttachedDynamicEmitter::cAttachedDynamicEmitter()
{
    Unknown200 = 0;
    Unknown204 = 0;
    Unknown208 = 0;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", _$_23cAttachedDynamicEmitter);
#ifdef SKIP_ASM
cAttachedDynamicEmitter::~cAttachedDynamicEmitter() {}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F17D0__Fv);
#ifdef SKIP_ASM
void func_002F17D0()
{
    D_004A3BB0 = reinterpret_cast<tUnknownAttachedEmitterType*>(
        new ("AttachedEmitterTypeData", 0, 0) char[20 * sizeof(tUnknownAttachedEmitterType)]);
    func_002F83B0();
    func_002F9838();
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F1810__Fv);
#ifdef SKIP_ASM
void func_002F1810()
{
    func_002F8FF8();
    func_002FA5F8();
    delete[] D_004A3BB0;
    D_004A3BB0 = 0;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", __18cAttachedEmitterFXP6cRider);
#ifdef SKIP_ASM
cAttachedEmitterFX::cAttachedEmitterFX(cRider* rider)
{
    mAnimModel = 0;
    mFERider = 0;
    mRider = rider;
    func_002F18D8();
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", __18cAttachedEmitterFXP8cFERider);
#ifdef SKIP_ASM
cAttachedEmitterFX::cAttachedEmitterFX(cFERider* rider)
{
    mAnimModel = 0;
    mRider = 0;
    mFERider = rider;
    func_002F18D8();
    func_002F1A00();
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F18D8__18cAttachedEmitterFX);
#ifdef SKIP_ASM
void cAttachedEmitterFX::func_002F18D8()
{
    if (D_004A3BB4 == 0)
        func_002F17D0();
    D_004A3BB4++;
    for (int i = 9; i >= 0; i--)
        mEmitters[i] = 0;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", _$_18cAttachedEmitterFX);
#ifdef SKIP_ASM
cAttachedEmitterFX::~cAttachedEmitterFX()
{
    if (--D_004A3BB4 == 0)
        func_002F1810();
    for (int i = 0; i < 10; i++) {
        delete mEmitters[i];
        mEmitters[i] = 0;
    }
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F19F0__18cAttachedEmitterFXP10cAnimModel);
#ifdef SKIP_ASM
void cAttachedEmitterFX::func_002F19F0(cAnimModel* model)
{
    mAnimModel = model;
    mBonesFound = 0;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F1A00__18cAttachedEmitterFX);
#ifdef SKIP_ASM
void cAttachedEmitterFX::func_002F1A00()
{
    UnknownA0 = 0;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F1A08__FPv);

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F2088__18cAttachedEmitterFX);
#ifdef SKIP_ASM
void cAttachedEmitterFX::func_002F2088()
{
    for (int i = 0; i < 10; i++) {
        if (mEmitters[i]) {
            int layer = 7;
            if (mFERider)
                layer = static_cast<int>(mFERider->mDrawLayer) < 0 ? 0x16 : mFERider->mDrawLayer + 1;
            cFERider* feRider = mFERider;
            if ((mRider && mRider->mIsRiderOnScreen) || (feRider && feRider->mVisible))
                mEmitters[i]->render(static_cast<eGMDrawLayer>(layer));
        }
    }
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F2130__18cAttachedEmitterFXii);
#ifdef SKIP_ASM
int cAttachedEmitterFX::func_002F2130(int type, int unknown)
{
    for (int i = 0; i < 10; i++) {
        if (!mEmitters[i]) {
            mEmitters[i] = new ("cAttachedDynamicEmitter", 0, 0) cAttachedDynamicEmitter;
            mEmitters[i]->Unknown200 = unknown;
            mEmitters[i]->Unknown204 = 0;
            mEmitters[i]->mType = D_004A3BB0 + type;
            mEmitters[i]->setupEmitter(reinterpret_cast<const tParticleData*>(mEmitters[i]->mType),
                                       mEmitters[i]->m_emitter.SeedX0);
            mEmitters[i]->reset();
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F2218__18cAttachedEmitterFXi);
#ifdef SKIP_ASM
void cAttachedEmitterFX::func_002F2218(int slot)
{
    delete mEmitters[slot];
    mEmitters[slot] = 0;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F2268__18cAttachedEmitterFXi);
#ifdef SKIP_ASM
void cAttachedEmitterFX::func_002F2268(int slot)
{
    mEmitters[slot]->Unknown204 = 1;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F2280__18cAttachedEmitterFXi);
#ifdef SKIP_ASM
void cAttachedEmitterFX::func_002F2280(int slot)
{
    mEmitters[slot]->Unknown204 = 0;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F2298__18cAttachedEmitterFXi);
#ifdef SKIP_ASM
void cAttachedEmitterFX::func_002F2298(int slot)
{
    mEmitters[slot]->m_enabled = false;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F22B0__18cAttachedEmitterFXi);
#ifdef SKIP_ASM
void cAttachedEmitterFX::func_002F22B0(int slot)
{
    mEmitters[slot]->m_enabled = true;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", func_002F22C8__18cAttachedEmitterFX);
#ifdef SKIP_ASM
void cAttachedEmitterFX::func_002F22C8()
{
    mBoneIndices[0] = mAnimModel->getBoneSkelIndex(0, "head");
    mBoneIndices[1] = mAnimModel->getBoneSkelIndex(0, "neck");
    mBoneIndices[2] = mAnimModel->getBoneSkelIndex(0, "upperspine");
    mBoneIndices[3] = mAnimModel->getBoneSkelIndex(0, "middlespine");
    mBoneIndices[4] = mAnimModel->getBoneSkelIndex(0, "lowerspine");
    mBoneIndices[5] = mAnimModel->getBoneSkelIndex(0, "hips");
    mBoneIndices[6] = mAnimModel->getBoneSkelIndex(0, "clavicleleft");
    mBoneIndices[7] = mAnimModel->getBoneSkelIndex(0, "bicepleft");
    mBoneIndices[8] = mAnimModel->getBoneSkelIndex(0, "biceptwistleft");
    mBoneIndices[9] = mAnimModel->getBoneSkelIndex(0, "forearmleft");
    mBoneIndices[10] = mAnimModel->getBoneSkelIndex(0, "handleft");
    mBoneIndices[11] = mAnimModel->getBoneSkelIndex(0, "clavicleright");
    mBoneIndices[12] = mAnimModel->getBoneSkelIndex(0, "bicepright");
    mBoneIndices[13] = mAnimModel->getBoneSkelIndex(0, "biceptwistright");
    mBoneIndices[14] = mAnimModel->getBoneSkelIndex(0, "forearmright");
    mBoneIndices[15] = mAnimModel->getBoneSkelIndex(0, "handright");
    mBoneIndices[16] = mAnimModel->getBoneSkelIndex(0, "thighleft");
    mBoneIndices[17] = mAnimModel->getBoneSkelIndex(0, "shinleft");
    mBoneIndices[18] = mAnimModel->getBoneSkelIndex(0, "footleft");
    mBoneIndices[19] = mAnimModel->getBoneSkelIndex(0, "thighright");
    mBoneIndices[20] = mAnimModel->getBoneSkelIndex(0, "shinright");
    mBoneIndices[21] = mAnimModel->getBoneSkelIndex(0, "footright");
    mBoneIndices[22] = mAnimModel->getBoneSkelIndex(1, "board_childg");
    mBoneIndices[23] = mAnimModel->getBoneSkelIndex(1, "board_childg");
    mBoneIndices[24] = mAnimModel->getBoneSkelIndex(1, "board_childg");
    mBoneIndices[25] = mAnimModel->getBoneSkelIndex(1, "board_childg");
    // An empty loop over the 26 indices; retail keeps it (probably a compiled-out check).
    for (int i = 25; i >= 0; i--) {
    }
    mBonesFound = 1;
}
#endif

