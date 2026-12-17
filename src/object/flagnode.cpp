#include "common.h"
#include "object/flagnode.h"
#include "util/objectinterface.h"
#include "replay/frameptr.h"
#include "render/graphicsman.h"
#include "object/instancenode.h"
#include "object/animobject.h"
#include "string.h"
#include "bx/appman.h"
#include "bx/bxutil.h"
#include "bx/memman.h"
#include "world/worldcache.h"
#include "eamath.h"
#include "util/objectinterface.h"

int cFlagSet::mgFrameToUpdateGridCounter = 0;

INCLUDE_ASM("object/flagnode", __10tFlagStateP13tMakeFlagData);
#ifdef SKIP_ASM
// The values are all read before the first is stored.
static inline void setVector(t3Vector& v, float x, float y, float z)
{
    v.Vector.X = x;
    v.Vector.Y = y;
    v.Vector.Z = z;
}

// Speeds are per second in the script data and per timer tick here.
tFlagState::tFlagState(tMakeFlagData* flagData)
{
    mBaseSideHeld = flagData->BaseSideHeld != 0;
    mOppositeSideHeld = flagData->OppositeSideHeld != 0;
    mPerpSideHeld = flagData->PerpSideHeld != 0;
    mOverSaturate = flagData->OverSaturate != 0;
    setVector(mLowWindMovement, flagData->LowWindX, flagData->LowWindY, flagData->LowWindZ);
    setVector(mHighWindMovement, flagData->HighWindX, flagData->HighWindY, flagData->HighWindZ);
    mMinWindFactor = flagData->MinWindFactor;
    mUScrollRate = flagData->UScroll * ticks2secs(1.0f);
    mVScrollRate = flagData->VScroll * ticks2secs(1.0f);
    mSpeed[0] = flagData->Speed1 * ticks2secs(1.0f);
    mMagnitude[0] = flagData->Magnitude1;
    mFrequency[0] = flagData->Frequency1;
    mSpeed[1] = flagData->Speed2 * ticks2secs(1.0f);
    mMagnitude[1] = flagData->Magnitude2;
    mFrequency[1] = flagData->Frequency2;
    mSpeed[2] = flagData->Speed3 * ticks2secs(1.0f);
    mMagnitude[2] = flagData->Magnitude3;
    mFrequency[2] = flagData->Frequency3;
    mSpeed[3] = flagData->Speed4 * ticks2secs(1.0f);
    mMagnitude[3] = flagData->Magnitude4;
    mFrequency[3] = flagData->Frequency4;
}
#endif

INCLUDE_ASM("object/flagnode", __9cFlagNodeiP15tInstanceRecordP13tMakeFlagData);
#ifdef SKIP_ASM
cFlagNode::cFlagNode(const int bucket, tInstanceRecord* pInst, tMakeFlagData* tData)
    : cInstanceNode(bucket, ATYPE_FLAG, pInst)
{
    pInst->m_iFlags = (pInst->m_iFlags & ~2u) | 4;
    tFlagState state(tData);
    cObjectInterface::getFlagManager()->AddFlag(pInst, &state);
}
#endif

INCLUDE_ASM("object/flagnode", __9cFlagNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFlagNode::cFlagNode(const int bucket, cBxReplayFrame* data) : cInstanceNode(bucket, data)
{
}
#endif

INCLUDE_ASM("object/flagnode", _$_9cFlagNode);
#ifdef SKIP_ASM
cFlagNode::~cFlagNode()
{
    cObjectInterface::getFlagManager()->RemoveFlag(Instance);
}
#endif

INCLUDE_ASM("object/flagnode", writeToReplayFrame__9cFlagNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlagNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/flagnode", render__9cFlagNode);
#ifdef SKIP_ASM
void cFlagNode::render()
{
}
#endif

INCLUDE_ASM("object/flagnode", __13tFlagSetState);
#ifdef SKIP_ASM
tFlagSetState::tFlagSetState()
{
    mModelID.m_uiRID = 0xFFFFFFFF;
    mCurrentNumInstances = 0;
}
#endif

INCLUDE_ASM("object/flagnode", __8cFlagSet);
#ifdef SKIP_ASM
cFlagSet::cFlagSet()
{
    mGridMesh = 0;
    mVerts = 0;
    for (int i = 0; i < 60; i++) {
        mInstances[i] = 0;
    }
    mFrameToUpdateGrid = mgFrameToUpdateGridCounter;
    mgFrameToUpdateGridCounter++;
    if (mgFrameToUpdateGridCounter >= 2) {
        mgFrameToUpdateGridCounter = 0;
    }
}
#endif

INCLUDE_ASM("object/flagnode", _$_8cFlagSet);
#ifdef SKIP_ASM
cFlagSet::~cFlagSet()
{
}
#endif

INCLUDE_ASM("object/flagnode", SameKind__8cFlagSetP10tFlagStateP15tInstanceRecord);
#ifdef SKIP_ASM
// True if this set already holds flags with the same model and settings as the new instance.
bool cFlagSet::SameKind(tFlagState* tData, tInstanceRecord* pInst)
{
    if (Empty()) {
        return false;
    }
    if (pInst->m_Model.m_pModel->m_RID.m_uiRID != mModelID.m_uiRID) {
        return false;
    }
    return memcmp(tData, &mFlagData, sizeof(tFlagState)) == 0;
}
#endif

INCLUDE_ASM("object/flagnode", AddFlag__8cFlagSetP10tFlagStateP15tInstanceRecord);
#ifdef SKIP_ASM
// The first flag of a set decides its kind and creates the mesh.
void cFlagSet::AddFlag(tFlagState* tData, tInstanceRecord* pInst)
{
    if (Empty()) {
        mFlagData = *tData;
        mModelID = pInst->m_Model.m_pModel->m_RID;
        CreateMesh(pInst);
    }
    mInstances[mCurrentNumInstances] = pInst;
    mCurrentNumInstances++;
}
#endif

INCLUDE_ASM("object/flagnode", RemoveFlag__8cFlagSetP15tInstanceRecord);
#ifdef SKIP_ASM
// Removes the flag, moving the last one into its place; the mesh goes with the last flag.
bool cFlagSet::RemoveFlag(tInstanceRecord* pInst)
{
    if (Empty()) {
        return false;
    }
    if (pInst->m_Model.m_pModel->m_RID.m_uiRID != mModelID.m_uiRID) {
        return false;
    }
    for (int i = 0; i < mCurrentNumInstances; i++) {
        if (mInstances[i]->m_RID.m_uiRID == pInst->m_RID.m_uiRID) {
            mInstances[i] = mInstances[mCurrentNumInstances - 1];
            mInstances[mCurrentNumInstances - 1] = 0;
            mCurrentNumInstances--;
            if (Empty()) {
                PurgeMesh();
            }
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("object/flagnode", CreateMesh__8cFlagSetP15tInstanceRecord);
#ifdef SKIP_ASM
// vector.h has no t3Vector scale yet; local to this file.
static inline t3Vector operator*(const t3Vector& v, float s)
{
    return t3Vector(v.Vector.X * s, v.Vector.Y * s, v.Vector.Z * s);
}

// A random float in [0, 1).
static inline float frandUnit()
{
    union {
        unsigned int i;
        float f;
    } value;
    value.i = (BXrand() & 0x7FFFFF) | 0x3F800000;
    return value.f - 1.0f;
}

// Builds the cloth grid from the instance's first quad: 8 by 2 vertices for a flag with almost no ripple, else 8 by 5.
void cFlagSet::CreateMesh(tInstanceRecord* pInst)
{
    for (int i = 0; i < 4; i++) {
        mFlagTime[i] = frandUnit();
    }
    mScrollU = 0.0f;
    mScrollV = 0.0f;
    cGraphicsMan* gfx = GrMan;
    t2Vector quv[4];
    tARGB qcol[4];
    t3Vector pos[4];
    gfx->GetMeshQuad(pInst, 0, pos, quv, qcol);
    if (mFlagData.mMagnitude[2] < 0.01f && mFlagData.mMagnitude[3] < 0.01f) {
        mFlagVertsHorizontal = 8;
        mFlagVertsVertical = 2;
    } else {
        mFlagVertsHorizontal = 8;
        mFlagVertsVertical = 5;
    }
    mfFlagVertsHorizontalMinusOne = static_cast<float>(mFlagVertsHorizontal - 1);
    mfFlagVertsVerticalMinusOne = static_cast<float>(mFlagVertsVertical - 1);
    mGridMesh = gfx->CreateGridMesh(mFlagVertsHorizontal, mFlagVertsVertical, 0x60000000);
    if (mGridMesh == 0) {
        return;
    }
    mVerts = new ("Flag Verts", 0x20000000, 0) t3Vector[mFlagVertsHorizontal * mFlagVertsVertical];
    t2Vector uv[50];
    tARGB col[50];
    int idx = 0;
    for (int row = 0; row < mFlagVertsVertical; row++) {
        for (int column = 0; column < mFlagVertsHorizontal; column++) {
            float fc = column / mfFlagVertsHorizontalMinusOne;
            float fr = row / mfFlagVertsVerticalMinusOne;
            mVerts[idx] = (pos[0] * (1.0f - fc) + pos[1] * fc) * (1.0f - fr) + (pos[2] * (1.0f - fc) + pos[3] * fc) * fr;
            uv[idx] = (quv[0] * (1.0f - fc) + quv[1] * fc) * (1.0f - fr) + (quv[2] * (1.0f - fc) + quv[3] * fc) * fr;
            col[idx].A = 1.0f;
            col[idx].R = (qcol[0].R * (1.0f - fc) + qcol[1].R * fc) * (1.0f - fr) +
                         (qcol[2].R * (1.0f - fc) + qcol[3].R * fc) * fr;
            col[idx].G = (qcol[0].G * (1.0f - fc) + qcol[1].G * fc) * (1.0f - fr) +
                         (qcol[2].G * (1.0f - fc) + qcol[3].G * fc) * fr;
            col[idx].B = (qcol[0].B * (1.0f - fc) + qcol[1].B * fc) * (1.0f - fr) +
                         (qcol[2].B * (1.0f - fc) + qcol[3].B * fc) * fr;
            idx++;
        }
    }
    t3Vector verts[50];
    updateGrid(verts);
    mGridMesh->Update(verts, col, uv);
}
#endif

INCLUDE_ASM("object/flagnode", PurgeMesh__8cFlagSet);
#ifdef SKIP_ASM
void cFlagSet::PurgeMesh()
{
    if (mGridMesh != 0) {
        GrMan->DeleteGridMesh(mGridMesh);
        mGridMesh = 0;
    }
    if (mVerts != 0) {
        delete[] mVerts;
        mVerts = 0;
    }
}
#endif

INCLUDE_ASM("object/flagnode", update__8cFlagSet);
#ifdef SKIP_ASM
// Runs the wave clocks, rebuilds the grid on this set's turn and scrolls the texture.
void cFlagSet::update()
{
    if (!cFlags::EnableUpdate() || Empty() || mGridMesh == 0) {
        return;
    }
    float windFactor = cObjectInterface::getFlagManager()->mCurrentWindFactor;
    float speed = mFlagData.mMinWindFactor + windFactor * (1.0f - mFlagData.mMinWindFactor);
    for (int i = 0; i < 4; i++) {
        mFlagTime[i] += mFlagData.mSpeed[i] * speed;
        if (mFlagTime[i] >= 1.0f) {
            mFlagTime[i] -= 1.0f;
        }
    }
    if (cObjectInterface::getAITick() % 2 == mFrameToUpdateGrid) {
        t3Vector verts[50];
        updateGrid(verts);
        mGridMesh->Update(verts);
    }
    if (mFlagData.mUScrollRate > 0.001f || mFlagData.mVScrollRate > 0.001f) {
        mScrollU += mFlagData.mUScrollRate;
        if (mScrollU > 1.0f) {
            mScrollU -= 1.0f;
        }
        mScrollV += mFlagData.mVScrollRate;
        if (mScrollV > 1.0f) {
            mScrollV -= 1.0f;
        }
    }
}
#endif

INCLUDE_ASM("object/flagnode", render__8cFlagSet);
#ifdef SKIP_ASM
// Draws every flag of the set that is loaded and on screen, with the scrolled texture matrix.
void cFlagSet::render()
{
    if (!cFlags::m_EnableRender) {
        return;
    }
    cGraphicsMan* grMan = GrMan;
    grMan->PushDrawState();
    *grMan->CurrentDrawState() = sDrawState::s_defaultDrawState;
    if (mFlagData.mOverSaturate) {
        // The context in a local gives retail's register order for the mask constants (a literal 0 is 99.23%).
        unsigned int context = 0;
        GrMan->CurrentDrawState()->alphaFix(0xFF, context);
        GrMan->CurrentDrawState()->blendMode(GM_SRCxFIX__DSTxONE_MINUS_FIX);
    } else {
        grMan->CurrentDrawState()->blendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    }
    for (int i = 0; i < mCurrentNumInstances; i++) {
        tInstanceRecord* instance = mInstances[i];
        if (cWorld::getTheWorld()->isValid(instance)) {
            int clipped = grMan->ClipBoundBox(t4Vector(instance->m_fvMin, 1.0f), t4Vector(instance->m_fvMax, 1.0f),
                                            grMan->GetNetMatrix());
            if (clipped != 1) {
                const t4Matrix& transform = instance->m_fmTransform;
                t4Matrix texMatrix;
                texMatrix.setIdentity();
                texMatrix.Matrix.M[3][0] = mScrollU;
                texMatrix.Matrix.M[3][1] = mScrollV;
                if (mGridMesh != 0) {
                    mGridMesh->Render(&transform, (const tMaterialBlockRecord*)instance->m_MaterialBlock,
                                      &texMatrix);
                } else {
                    grMan->RenderModel(instance, 0, 0, 0);
                }
            }
        }
    }
    grMan->PopDrawState();
}
#endif

INCLUDE_ASM("object/flagnode", updateGrid__8cFlagSetP8t3Vector);
#ifdef SKIP_ASM
// Animates the flag grid into verts: sine waves along the columns, then ripples per vertex.
void cFlagSet::updateGrid(t3Vector* verts)
{
    bool bothHeld = mFlagData.mBaseSideHeld != 0 && mFlagData.mOppositeSideHeld != 0;
    bool neitherHeld = mFlagData.mBaseSideHeld == 0 && mFlagData.mOppositeSideHeld == 0;
    float wind = mFlagData.mMinWindFactor +
                 cObjectInterface::getFlagManager()->mCurrentWindFactor * (1.0f - mFlagData.mMinWindFactor);
    float aTime[4];
    float mag[4];
    for (int i = 0; i < 4; i++) {
        aTime[i] = mFlagTime[i] * -(2.0f * EA::Math::kPi);
        mag[i] = mFlagData.mMagnitude[i] * wind;
    }
    t3Vector horizontalOffset[10];
    float fi = 0.0f;
    float accX = 0.0f;
    float accY = 0.0f;
    for (int i = 0; i < mFlagVertsHorizontal; i++) {
        float iRatio = fi / mfFlagVertsHorizontalMinusOne;
        float iRatioMultiplier = iRatio;
        int idx = i;
        if (neitherHeld) {
            iRatioMultiplier = 1.0f;
        } else if (bothHeld) {
            if (iRatio > 0.5f) {
                iRatioMultiplier = 1.0f - iRatio;
            }
        } else if (mFlagData.mOppositeSideHeld == 1) {
            idx = mFlagVertsHorizontal - i - 1;
        }
        float waveSin;
        float waveCos;
        cSinCosTable::sincos(aTime[0] + iRatio * (2.0f * EA::Math::kPi) * mFlagData.mFrequency[0], waveSin, waveCos);
        if (!bothHeld) {
            accX += mag[0] * iRatioMultiplier * waveCos;
        }
        horizontalOffset[idx] = t3Vector(mag[0] * iRatioMultiplier * waveSin, accX, 0.0f);
        cSinCosTable::sincos(aTime[1] + iRatio * (2.0f * EA::Math::kPi) * mFlagData.mFrequency[1], waveSin, waveCos);
        if (!bothHeld) {
            accY += mag[1] * iRatioMultiplier * waveCos;
        }
        horizontalOffset[idx] += t3Vector(mag[1] * iRatioMultiplier * waveSin, accY, 0.0f);
        t3Vector highWind = mFlagData.mHighWindMovement * iRatioMultiplier * wind;
        t3Vector lowWind = mFlagData.mLowWindMovement * iRatioMultiplier * (1.0f - wind);
        horizontalOffset[idx] += highWind + lowWind;
        fi += 1.0f;
    }
    int vertexIndex = 0;
    float fj = 0.0f;
    for (int j = 0; j < mFlagVertsVertical; j++) {
        float fi2 = 0.0f;
        for (int i = 0; i < mFlagVertsHorizontal; i++, fi2 += 1.0f) {
            float iRatioMultiplier = fi2 / mfFlagVertsHorizontalMinusOne;
            float jRatio = fj / mfFlagVertsVerticalMinusOne;
            float iRatio = iRatioMultiplier;
            if (bothHeld) {
                if (iRatio > 0.5f) {
                    iRatioMultiplier = 1.0f - iRatio;
                }
            } else if (mFlagData.mOppositeSideHeld == 1) {
                iRatioMultiplier = 1.0f - iRatio;
                iRatio = iRatioMultiplier;
            } else if (neitherHeld) {
                iRatioMultiplier = 1.0f;
            }
            if (mFlagData.mPerpSideHeld && jRatio == 0.0f) {
                verts[vertexIndex] = mVerts[vertexIndex];
            } else {
                verts[vertexIndex] = mVerts[vertexIndex] + horizontalOffset[i];
                if (iRatio > 0.0f && mag[2] > 0.01f) {
                    float waveSin;
                    float waveCos;
                    float tRatio = (iRatio + jRatio) * 0.5f;
                    float tRatioMultiplier = (iRatioMultiplier + jRatio) * 0.5f;
                    cSinCosTable::sincos(aTime[2] + tRatio * (mFlagData.mFrequency[2] * (2.0f * EA::Math::kPi)), waveSin,
                                         waveCos);
                    verts[vertexIndex] += t3Vector(mag[2] * iRatioMultiplier * waveSin, mag[2] * tRatioMultiplier * waveCos,
                                                   mag[2] * jRatio * waveSin);
                }
                if (iRatio > 0.0f && mag[3] > 0.01f) {
                    float waveSin;
                    float waveCos;
                    float tRatio = (iRatio + jRatio) * 0.5f;
                    float tRatioMultiplier = (iRatioMultiplier + jRatio) * 0.5f;
                    cSinCosTable::sincos(aTime[3] + tRatio * (mFlagData.mFrequency[3] * (2.0f * EA::Math::kPi)), waveSin,
                                         waveCos);
                    verts[vertexIndex] += t3Vector(mag[3] * iRatioMultiplier * waveSin, mag[3] * tRatioMultiplier * waveCos,
                                                   mag[3] * (1.0f - jRatio) * waveSin);
                }
                vertexIndex++;
            }
        }
        fj += 1.0f;
    }
}
#endif

INCLUDE_ASM("object/flagnode", writeToReplayFrame__8cFlagSetP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlagSet::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(static_cast<tFlagSetState*>(this)), sizeof(tFlagSetState));
    for (int i = 0; i < mCurrentNumInstances; i++) {
        data->writeReplayInstance(mInstances[i]);
    }
}
#endif

INCLUDE_ASM("object/flagnode", readFromReplayFrame__8cFlagSetP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlagSet::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(static_cast<tFlagSetState*>(this)), sizeof(tFlagSetState));
    for (int i = 0; i < mCurrentNumInstances; i++) {
        mInstances[i] = data->readReplayInstance();
    }
    if (mCurrentNumInstances > 0) {
        CreateMesh(mInstances[0]);
    }
}
#endif

INCLUDE_ASM("object/flagnode", __12cFlagManageri);
#ifdef SKIP_ASM
cFlagManager::cFlagManager(int bucket)
    : cObjNode(bucket)
{
    mWindBase = 0.5f;
    mWindDelta = 0.25f;
    mWindTime = 0.0f;
    mCurrentWindFactor = 0.0f;
}
#endif

INCLUDE_ASM("object/flagnode", _$_12cFlagManager);
#ifdef SKIP_ASM
cFlagManager::~cFlagManager()
{
}
#endif

INCLUDE_ASM("object/flagnode", AddFlag__12cFlagManagerP15tInstanceRecordP10tFlagState);
#ifdef SKIP_ASM
// Puts the instance's flag in a set of its kind, or starts a new set in an empty one.
void cFlagManager::AddFlag(tInstanceRecord* instance, tFlagState* flagData)
{
    for (int i = 0; i < 15; i++) {
        if (!mFlagSets[i].Empty() && mFlagSets[i].SameKind(flagData, instance)) {
            mFlagSets[i].AddFlag(flagData, instance);
            return;
        }
    }
    for (int i = 0; i < 15; i++) {
        if (mFlagSets[i].Empty()) {
            mFlagSets[i].AddFlag(flagData, instance);
            return;
        }
    }
}
#endif

INCLUDE_ASM("object/flagnode", RemoveFlag__12cFlagManagerP15tInstanceRecord);
#ifdef SKIP_ASM
// Takes the instance's flag out of whichever set holds it.
void cFlagManager::RemoveFlag(tInstanceRecord* instance)
{
    for (int i = 0; i < 15; i++) {
        if (!mFlagSets[i].Empty() && mFlagSets[i].RemoveFlag(instance)) {
            return;
        }
    }
}
#endif

INCLUDE_ASM("object/flagnode", update__12cFlagManager);
#ifdef SKIP_ASM
// Once a second the wind moves to a new base with a random change of up to the peak's gust strength, kept
// within 0 to 1; the factor blends towards it. Then every set in use is updated.
void cFlagManager::update()
{
    float gust = 0.15f;
    switch (cObjectInterface::getPeakNumber()) {
    case 1:
        break;
    case 2:
        gust = 0.3f;
        break;
    case 3:
        gust = 0.45f;
        break;
    }
    mWindTime += 1.0f / cAppMan::getAppMan()->getTimerHz();
    if (mWindTime >= 1.0f) {
        mWindTime -= 1.0f;
        mWindBase += mWindDelta;
        mWindDelta = frand(-gust, gust);
        if (mWindBase + mWindDelta < 0.0f) {
            mWindDelta = -mWindBase;
        }
        if (mWindBase + mWindDelta > 1.0f) {
            mWindDelta = 1.0f - mWindBase;
        }
    }
    mCurrentWindFactor = mWindBase + mWindDelta * mWindTime;
    for (int i = 0; i < 15; i++) {
        if (!mFlagSets[i].Empty()) {
            mFlagSets[i].update();
        }
    }
}
#endif

INCLUDE_ASM("object/flagnode", render__12cFlagManager);
#ifdef SKIP_ASM
void cFlagManager::render()
{
    for (int i = 0; i < 15; i++) {
        cFlagSet* flags = &mFlagSets[i];
        if (flags->mCurrentNumInstances != 0) {
            flags->render();
        }
    }
}
#endif

INCLUDE_ASM("object/flagnode", writeToReplayFrame__12cFlagManagerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlagManager::writeToReplayFrame(cBxReplayFrame* data)
{
    for (int i = 0; i < 15; i++) {
        mFlagSets[i].writeToReplayFrame(data);
    }
}
#endif

INCLUDE_ASM("object/flagnode", readFromReplayFrame__12cFlagManagerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlagManager::readFromReplayFrame(cBxReplayFrame* data)
{
    for (int i = 0; i < 15; i++) {
        mFlagSets[i].readFromReplayFrame(data);
    }
}
#endif

INCLUDE_RODATA("object/flagnode", D_0048E850);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int cFlags::m_EnableUpdate = 1;
int cFlags::m_EnableRender = 1;
#endif
