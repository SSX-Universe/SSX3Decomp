#include "common.h"
#include "visualfx/attachedemitterfx.h"
#include "visualfx/boardwakefx.h"
#include "visualfx/splashfx.h"
#include "bx/memman.h"
#include "ai/rider.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"

tAttachedEmitterType* mEmitterDataArray = 0;
int gNumAttachedEmitters = 0;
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

INCLUDE_ASM("visualfx/attachedemitterfx", initAttachedEmitterTypes__Fv);
#ifdef SKIP_ASM
void initAttachedEmitterTypes()
{
    mEmitterDataArray = reinterpret_cast<tAttachedEmitterType*>(
        new ("AttachedEmitterTypeData", 0, 0) char[20 * sizeof(tAttachedEmitterType)]);
    fillEmitterTypes0To9();
    fillEmitterTypes10To19();
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", purgeAttachedEmitterTypes__Fv);
#ifdef SKIP_ASM
void purgeAttachedEmitterTypes()
{
    func_002F8FF8();
    func_002FA5F8();
    delete[] mEmitterDataArray;
    mEmitterDataArray = 0;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", __18cAttachedEmitterFXP6cRider);
#ifdef SKIP_ASM
cAttachedEmitterFX::cAttachedEmitterFX(cRider* rider)
{
    mAnimModel = 0;
    mFERider = 0;
    mRider = rider;
    init();
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", __18cAttachedEmitterFXP8cFERider);
#ifdef SKIP_ASM
cAttachedEmitterFX::cAttachedEmitterFX(cFERider* rider)
{
    mAnimModel = 0;
    mRider = 0;
    mFERider = rider;
    init();
    func_002F1A00();
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", init__18cAttachedEmitterFX);
#ifdef SKIP_ASM
void cAttachedEmitterFX::init()
{
    if (gNumAttachedEmitters == 0)
        initAttachedEmitterTypes();
    gNumAttachedEmitters++;
    for (int i = 9; i >= 0; i--)
        mEmitters[i] = 0;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", _$_18cAttachedEmitterFX);
#ifdef SKIP_ASM
cAttachedEmitterFX::~cAttachedEmitterFX()
{
    if (--gNumAttachedEmitters == 0)
        purgeAttachedEmitterTypes();
    for (int i = 0; i < 10; i++) {
        delete mEmitters[i];
        mEmitters[i] = 0;
    }
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", setAnimModel__18cAttachedEmitterFXP10cAnimModel);
#ifdef SKIP_ASM
void cAttachedEmitterFX::setAnimModel(cAnimModel* model)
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

INCLUDE_ASM("visualfx/attachedemitterfx", updateAttachedEmitters__FPv);
#ifdef SKIP_ASM
// Updates the emitters of a cAttachedEmitterFX (fx): each moves to its bone (plus its type's offset, turned by the
// bone) and emits when it isn't stopped, the rider's speed is in its type's range (km/h) and its chance and noise
// pulse allow. Bones 23 and 24 sit 75 to either side; bone 25 is spread at random and sets UnknownA0.
void updateAttachedEmitters(void* data)
{
    cAttachedEmitterFX* fx = static_cast<cAttachedEmitterFX*>(data);
    if (!fx->mBonesFound) {
        fx->findBones();
    }
    t4Vector velocity = t4Vector::Zero;
    fx->UnknownA0 = 0;
    t4Vector normal;
    normal.Vector.X = 0.0f;
    normal.Vector.Y = 0.0f;
    normal.Vector.Z = 1.0f;
    normal.Vector.W = 1.0f;
    if (fx->mRider) {
        velocity = fx->mRider->getVelocity();
        normal = fx->mRider->getGroundNormal();
    }
    float speed = ~velocity;
    for (int i = 0; i < 10; i++) {
        int emit = 0;
        if (!fx->mEmitters[i]) {
            continue;
        }
        tAttachedEmitterType* type = fx->mEmitters[i]->mType;
        if (fx->mEmitters[i]->Unknown204 == 0 && type->MinSpeed * 27.777779f <= speed &&
            speed <= type->MaxSpeed * 27.777779f) {
            emit = 1;
        }
        if (type->Chance < 0.99f && type->Chance < FXRand(1.0f)) {
            emit = 0;
        }
        if (type->Pulse < 0.99f) {
            fx->mEmitters[i]->Unknown208 += type->PulseRate * 0.016666668f;
            if (fx->mEmitters[i]->Unknown208 >= 4.0f) {
                fx->mEmitters[i]->Unknown208 -= 4.0f;
            }
            if (type->Pulse < (perlinNoise(fx->mEmitters[i]->Unknown208, 3) + 1.0f) * 0.5f) {
                emit = 0;
            }
        }
        const t4Matrix& bone = fx->mAnimModel->SkelMatrices[fx->mBoneIndices[fx->mEmitters[i]->Unknown200]];
        t4Vector position = bone.getOffset();
        {
            float x = type->OffsetX;
            float y = type->OffsetY;
            float z = type->OffsetZ;
            t4Vector offset;
            offset.Vector.X = x;
            offset.Vector.Y = y;
            offset.Vector.Z = z;
            offset.Vector.W = 1.0f;
            int bone = fx->mEmitters[i]->Unknown200;
            // Set in each arm that uses it, as in DevvyDont: retail loads the 75 in each arm (x + 75.0f directly is
            // 97.52%).
            float side;
            if (bone == 25) {
                fx->UnknownA0 = 1;
                float spreadX = FXRand(-85.0f, 85.0f);
                float spreadZ = FXRand(-14.0f, 14.0f);
                offset.Vector.X = x + spreadX;
                offset.Vector.Z = z + spreadZ;
            } else if (bone == 23) {
                side = 75.0f;
                offset.Vector.X = x + side;
            } else if (bone == 24) {
                side = 75.0f;
                offset.Vector.X = x - side;
            }
            offset.Vector.X *= fx->mAnimModel->ScaleVect.Vector.X;
            offset.Vector.Y *= fx->mAnimModel->ScaleVect.Vector.Y;
            offset.Vector.Z *= fx->mAnimModel->ScaleVect.Vector.Z;
            if (offset.Vector.X != 0.0f || offset.Vector.Y != 0.0f || offset.Vector.Z != 0.0f) {
                t4Matrix boneMatrix = fx->mAnimModel->SkelMatrices[fx->mBoneIndices[fx->mEmitters[i]->Unknown200]];
                boneMatrix.setOffset(t4Vector::Zero);
                offset = boneMatrix * offset;
                position += offset;
            }
        }
        if (emit) {
            t4Vector emitVelocity =
                velocity * type->VelScale + normal * type->NormalScale + normal * type->NormalSpeedScale * speed;
            if (type->DirX != 0.0f || type->DirY != 0.0f || type->DirZ != 0.0f) {
                t4Matrix boneMatrix = fx->mAnimModel->SkelMatrices[fx->mBoneIndices[fx->mEmitters[i]->Unknown200]];
                boneMatrix.setOffset(t4Vector::Zero);
                float x = type->DirX;
                float y = type->DirY;
                float z = type->DirZ;
                t4Vector direction;
                direction.Vector.X = x;
                direction.Vector.Y = y;
                direction.Vector.Z = z;
                direction.Vector.W = 1.0f;
                direction = boneMatrix * direction;
                emitVelocity += direction;
            }
            fx->mEmitters[i]->updateBASE(&position, &emitVelocity, true, 0.016666668f);
        } else {
            fx->mEmitters[i]->updateBASE(&position, 0, false, 0.016666668f);
        }
    }
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", render__18cAttachedEmitterFX);
#ifdef SKIP_ASM
void cAttachedEmitterFX::render()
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

INCLUDE_ASM("visualfx/attachedemitterfx", addEmitter__18cAttachedEmitterFXii);
#ifdef SKIP_ASM
int cAttachedEmitterFX::addEmitter(int type, int unknown)
{
    for (int i = 0; i < 10; i++) {
        if (!mEmitters[i]) {
            mEmitters[i] = new ("cAttachedDynamicEmitter", 0, 0) cAttachedDynamicEmitter;
            mEmitters[i]->Unknown200 = unknown;
            mEmitters[i]->Unknown204 = 0;
            mEmitters[i]->mType = mEmitterDataArray + type;
            mEmitters[i]->setupEmitter(reinterpret_cast<const tParticleData*>(mEmitters[i]->mType),
                                       mEmitters[i]->m_emitter.SeedX0);
            mEmitters[i]->reset();
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", removeEmitter__18cAttachedEmitterFXi);
#ifdef SKIP_ASM
void cAttachedEmitterFX::removeEmitter(int slot)
{
    delete mEmitters[slot];
    mEmitters[slot] = 0;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", stopEmitter__18cAttachedEmitterFXi);
#ifdef SKIP_ASM
void cAttachedEmitterFX::stopEmitter(int slot)
{
    mEmitters[slot]->Unknown204 = 1;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", startEmitter__18cAttachedEmitterFXi);
#ifdef SKIP_ASM
void cAttachedEmitterFX::startEmitter(int slot)
{
    mEmitters[slot]->Unknown204 = 0;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", disableEmitter__18cAttachedEmitterFXi);
#ifdef SKIP_ASM
void cAttachedEmitterFX::disableEmitter(int slot)
{
    mEmitters[slot]->m_enabled = false;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", enableEmitter__18cAttachedEmitterFXi);
#ifdef SKIP_ASM
void cAttachedEmitterFX::enableEmitter(int slot)
{
    mEmitters[slot]->m_enabled = true;
}
#endif

INCLUDE_ASM("visualfx/attachedemitterfx", findBones__18cAttachedEmitterFX);
#ifdef SKIP_ASM
void cAttachedEmitterFX::findBones()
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

