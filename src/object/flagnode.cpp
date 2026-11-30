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
#include "util/objectinterface.h"

INCLUDE_ASM("object/flagnode", __10tFlagStateP13tMakeFlagData);
#ifdef SKIP_ASM
// The values are all read before the first is stored.
static inline void setVector(t3Vector& v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

// Speeds are per second in the script data and per timer tick here.
tFlagState::tFlagState(tMakeFlagData* data)
{
    mBaseSideHeld = data->BaseSideHeld != 0;
    mOppositeSideHeld = data->OppositeSideHeld != 0;
    mPerpSideHeld = data->PerpSideHeld != 0;
    mOverSaturate = data->OverSaturate != 0;
    setVector(mLowWindMovement, data->LowWindX, data->LowWindY, data->LowWindZ);
    setVector(mHighWindMovement, data->HighWindX, data->HighWindY, data->HighWindZ);
    mMinWindFactor = data->MinWindFactor;
    mUScrollRate = data->UScroll * ticks2secs(1.0f);
    mVScrollRate = data->VScroll * ticks2secs(1.0f);
    mSpeed[0] = data->Speed1 * ticks2secs(1.0f);
    mMagnitude[0] = data->Magnitude1;
    mFrequency[0] = data->Frequency1;
    mSpeed[1] = data->Speed2 * ticks2secs(1.0f);
    mMagnitude[1] = data->Magnitude2;
    mFrequency[1] = data->Frequency2;
    mSpeed[2] = data->Speed3 * ticks2secs(1.0f);
    mMagnitude[2] = data->Magnitude3;
    mFrequency[2] = data->Frequency3;
    mSpeed[3] = data->Speed4 * ticks2secs(1.0f);
    mMagnitude[3] = data->Magnitude4;
    mFrequency[3] = data->Frequency4;
}
#endif

INCLUDE_ASM("object/flagnode", __9cFlagNodeiP15tInstanceRecordP13tMakeFlagData);
#ifdef SKIP_ASM
cFlagNode::cFlagNode(const int id, tInstanceRecord* instance, tMakeFlagData* data)
    : cInstanceNode(id, static_cast<tObjNodeType>(0xA), instance)
{
    instance->m_iFlags = (instance->m_iFlags & ~2u) | 4;
    tFlagState state(data);
    cObjectInterface::getFlagManager()->AddFlag(instance, &state);
}
#endif

INCLUDE_ASM("object/flagnode", __9cFlagNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFlagNode::cFlagNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data)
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
    mModelID.m_ID = 0xFFFFFFFF;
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
bool cFlagSet::SameKind(tFlagState* state, tInstanceRecord* instance)
{
    if (Empty()) {
        return false;
    }
    if (instance->m_pModel->m_RID.m_ID != mModelID.m_ID) {
        return false;
    }
    return memcmp(state, &mFlagData, sizeof(tFlagState)) == 0;
}
#endif

INCLUDE_ASM("object/flagnode", AddFlag__8cFlagSetP10tFlagStateP15tInstanceRecord);
#ifdef SKIP_ASM
// The first flag of a set decides its kind and creates the mesh.
void cFlagSet::AddFlag(tFlagState* state, tInstanceRecord* instance)
{
    if (Empty()) {
        mFlagData = *state;
        mModelID = instance->m_pModel->m_RID;
        CreateMesh(instance);
    }
    mInstances[mCurrentNumInstances] = instance;
    mCurrentNumInstances++;
}
#endif

INCLUDE_ASM("object/flagnode", RemoveFlag__8cFlagSetP15tInstanceRecord);
#ifdef SKIP_ASM
// Removes the flag, moving the last one into its place; the mesh goes with the last flag.
bool cFlagSet::RemoveFlag(tInstanceRecord* instance)
{
    if (Empty()) {
        return false;
    }
    if (instance->m_pModel->m_RID.m_ID != mModelID.m_ID) {
        return false;
    }
    for (int i = 0; i < mCurrentNumInstances; i++) {
        if (mInstances[i]->m_RID.m_ID == instance->m_RID.m_ID) {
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

INCLUDE_ASM("object/flagnode", PurgeMesh__8cFlagSet);
#ifdef SKIP_ASM
void cFlagSet::PurgeMesh()
{
    if (mGridMesh != 0) {
        D_004A5B80->DeleteGridMesh(mGridMesh);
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

INCLUDE_ASM("object/flagnode", updateGrid__8cFlagSetP8t3Vector);

INCLUDE_ASM("object/flagnode", writeToReplayFrame__8cFlagSetP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlagSet::writeToReplayFrame(cBxReplayFrame* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<tFlagSetState*>(this)), sizeof(tFlagSetState));
    for (int i = 0; i < mCurrentNumInstances; i++) {
        frame->writeReplayInstance(mInstances[i]);
    }
}
#endif

INCLUDE_ASM("object/flagnode", readFromReplayFrame__8cFlagSetP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlagSet::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<tFlagSetState*>(this)), sizeof(tFlagSetState));
    for (int i = 0; i < mCurrentNumInstances; i++) {
        mInstances[i] = frame->readReplayInstance();
    }
    if (mCurrentNumInstances > 0) {
        CreateMesh(mInstances[0]);
    }
}
#endif

INCLUDE_ASM("object/flagnode", __12cFlagManageri);
#ifdef SKIP_ASM
cFlagManager::cFlagManager(int id)
    : cObjNode(id)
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
void cFlagManager::AddFlag(tInstanceRecord* instance, tFlagState* state)
{
    for (int i = 0; i < 15; i++) {
        if (!mFlagSets[i].Empty() && mFlagSets[i].SameKind(state, instance)) {
            mFlagSets[i].AddFlag(state, instance);
            return;
        }
    }
    for (int i = 0; i < 15; i++) {
        if (mFlagSets[i].Empty()) {
            mFlagSets[i].AddFlag(state, instance);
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
void cFlagManager::writeToReplayFrame(cBxReplayFrame* frame)
{
    for (int i = 0; i < 15; i++) {
        mFlagSets[i].writeToReplayFrame(frame);
    }
}
#endif

INCLUDE_ASM("object/flagnode", readFromReplayFrame__12cFlagManagerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlagManager::readFromReplayFrame(cBxReplayFrame* frame)
{
    for (int i = 0; i < 15; i++) {
        mFlagSets[i].readFromReplayFrame(frame);
    }
}
#endif

