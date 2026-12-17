#include "common.h"
#include "object/animteeter.h"
#include "object/instancenode.h"
#include "wscript/wscriptargs.h"
#include "bx/appman.h"
#include "object/keyframeanim.h"
#include "bx/replayframe.h"
#include "eamath.h"
#include "intersect/intersectinfo.h"
#include "world/chunkresolve.h"
#include "util/objectinterface.h"

INCLUDE_ASM("object/animteeter", __15cAnimTeeterNodeiP15tInstanceRecordPC19tMakeAnimTeeterData);
#ifdef SKIP_ASM
// Times in the data are in 30ths of a second; a negative from or to time means the animation's start or end.
cAnimTeeterNode::cAnimTeeterNode(const int bucket, tInstanceRecord* pInstance, const tMakeAnimTeeterData* adata)
    : cAnimNode(bucket, ATYPE_ANIMTEETER, pInstance, false)
{
    tModelRecord* model = pInstance->m_Model.m_pModel;
    float start = 0.0f;
    if (AnimFrames) {
        start = AnimFrames->getStartTime();
    }
    FromTime = adata->FromTime >= 0.0f ? adata->FromTime * (1.0f / 30.0f) : start;
    ToTime = adata->ToTime < 0.0f ? model->m_fAnimTime : adata->ToTime * (1.0f / 30.0f);
    BounceFactor = adata->BounceFactor;
    TorqueScale = adata->TorqueScale * 1.0e-6f;
    MaxAnimSpeed = adata->MaxSpeed * (1.0f / 30.0f) / (float)cAppMan::TheAppMan->getTimerHz();
    AnimSign = adata->AnimSign;
    PivotTime = adata->PivotTime * (1.0f / 30.0f);
    Damp = adata->Damp;
    Spring = adata->Spring;
    setRootTransformDirty();
    TorqueSum = 0.0f;
    AnimSpeed = 0.0f;
    W = 0.0f;
}
#endif

INCLUDE_ASM("object/animteeter", __15cAnimTeeterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimTeeterNode::cAnimTeeterNode(const int bucket, cBxReplayFrame* data) : cAnimNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimTeeterNodeState*>(this)), sizeof(cAnimTeeterNodeState));
    setRootTransformDirty();
}
#endif

INCLUDE_ASM("object/animteeter", updateNode__15cAnimTeeterNode);
#ifdef SKIP_ASM
// Integrates the spring and damper, bouncing off the ends of the animation range.
bool cAnimTeeterNode::updateNode()
{
    FrameStart = CurrTime;
    float dt = cObjectInterface::getUpdateTime();
    float torque = TorqueScale * TorqueSum;
    if (TorqueScale < 0.0f) {
        torque = -torque;
    }
    float accel = -Spring * (CurrTime - PivotTime) + torque;
    accel += -Damp * W;
    AnimSpeed = W * dt;
    if (MaxAnimSpeed < EA::Math::fAbs(AnimSpeed)) {
        if (AnimSpeed < 0.0f) {
            AnimSpeed = -MaxAnimSpeed;
        } else {
            AnimSpeed = MaxAnimSpeed;
        }
    }
    CurrTime += AnimSpeed;
    FrameEnd = CurrTime;
    W += accel * dt;
    if (CurrTime < FromTime) {
        CurrTime = FromTime;
        if (0.1f < EA::Math::fAbs(W)) {
            W *= BounceFactor;
        } else {
            AnimSpeed = 0.0f;
            W = 0.0f;
        }
    } else if (ToTime < CurrTime) {
        CurrTime = ToTime;
        if (0.1f < EA::Math::fAbs(W)) {
            W *= BounceFactor;
        } else {
            AnimSpeed = 0.0f;
            W = 0.0f;
        }
    }
    TorqueSum = 0.0f;
    CacheTime = CurrTime;
    if (!frameUpdate()) {
        return false;
    }
    setRootTransformDirty();
    return true;
}
#endif

INCLUDE_ASM("object/animteeter", getAnimSpeed__15cAnimTeeterNode);
#ifdef SKIP_ASM
// 0 when the animation is stopped at the end it is running towards.
float cAnimTeeterNode::getAnimSpeed()
{
    if (CurrTime <= FromTime && AnimSpeed < 0.0f) {
        return 0.0f;
    }
    if (CurrTime >= ToTime && AnimSpeed > 0.0f) {
        return 0.0f;
    }
    return AnimSpeed;
}
#endif

INCLUDE_ASM("object/animteeter", applyForce__15cAnimTeeterNodeRC14tIntersectInfoRC8t4Vector);
#ifdef SKIP_ASM
// Adds the torque of a push of more than 100 on one of the animated meshes: the part of r x force about the mesh's
// y axis, with r turned round for a negative TorqueScale and for the meshes flagged in AnimSign.
void cAnimTeeterNode::applyForce(const tIntersectInfo& intInfo, const t4Vector& force)
{
    if (intInfo.Mesh >= 0 &&
        reinterpret_cast<tMeshHeirarchyRecord*>(Instance->m_Model.m_pModel->m_MeshHeirarchy)[intInfo.Mesh].m_MeshAnim.m_iAnim != 0) {
        const t4Matrix* transform = getAnimMat(intInfo.Mesh);
        const t4Matrix* mat = transform; // retail keeps a second copy of the pointer for the axis
        if (~force > 100.0f) {
            t4Vector r = intInfo.Ipos - transform->getOffset();
            if (TorqueScale < 0.0f) {
                r = -r;
            }
            if ((AnimSign >> intInfo.Mesh) & 1) {
                r = -r;
            }
            t4Vector axis = *mat * t4Vector::YAxis;
            TorqueSum += axis * (r % force);
        }
    }
}
#endif

INCLUDE_ASM("object/animteeter", writeToReplayFrame__15cAnimTeeterNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes the cAnimNode part, then its own teeter state.
void cAnimTeeterNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cAnimTeeterNodeState*>(this)), sizeof(cAnimTeeterNodeState));
}
#endif
