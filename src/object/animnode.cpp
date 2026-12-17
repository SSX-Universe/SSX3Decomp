#include "common.h"
#include "util/objectinterface.h"
#include "bx/memman.h"
#include "object/animnode.h"
#include "intersect/intersectinfo.h"
#include "object/instancenode.h"
#include "object/keyframeanim.h"
#include "world/chunkresolve.h"
#include "bx/replayframe.h"
#include "bx/appman.h"
#include "eamath.h"

INCLUDE_ASM("object/animnode", __9cAnimNodei12tObjNodeTypeP15tInstanceRecordb);
#ifdef SKIP_ASM
// Starts the animation at the first mesh's start time.
cAnimNode::cAnimNode(const int bucket, tObjNodeType type, tInstanceRecord* pInstance, bool forceVisible)
    : cMoveNode(bucket, type, pInstance)
{
    cInstanceNode* node = this; // retail keeps the base pointer for the Instance reads
    t4Matrix*& animMats = AnimMats;
    animMats = new ("AnimMats", 0x20000000, 0) t4Matrix[node->Instance->m_Model.m_pModel->m_iNumMeshes];
    setAnimMeshCache();
    float startTime = 0.0f;
    if (AnimFrames) {
        startTime = AnimFrames->getStartTime();
    }
    CurrTime = startTime;
    CacheTime = startTime;
    MeshVelocityDirty = true;
    clearFrameEvent();
    if (forceVisible || (Instance->m_iFlags & 1)) {
        Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    }
    cacheFrame();
}
#endif

INCLUDE_ASM("object/animnode", __9cAnimNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimNode::cAnimNode(const int bucket, cBxReplayFrame* data)
    : cMoveNode(bucket, data)
{
    cInstanceNode* node = this; // retail keeps the base pointer for the Instance read
    t4Matrix*& animMats = AnimMats; // and takes the member's address before the allocation
    animMats = new ("AnimMats", 0x20000000, 0) t4Matrix[node->Instance->m_Model.m_pModel->m_iNumMeshes];
    setAnimMeshCache();
    data->read(reinterpret_cast<char*>(static_cast<cAnimNodeState*>(this)), sizeof(cAnimNodeState));
    // The tag word that writeToReplayFrame writes.
    int tag;
    data->read(reinterpret_cast<char*>(&tag), sizeof(tag));
    cacheFrame();
}
#endif

INCLUDE_ASM("object/animnode", _$_9cAnimNode);
#ifdef SKIP_ASM
cAnimNode::~cAnimNode()
{
    delete[] AnimMats;
    delete[] AnimFrames;
    delete[] MeshVelocity;
}
#endif

INCLUDE_ASM("object/animnode", updateRootTransform__9cAnimNode);
#ifdef SKIP_ASM
void cAnimNode::updateRootTransform()
{
    cacheFrame();
    makeAnimMats(getRootTransform(), AnimMats);
    resetRootTransformDirty();
}
#endif

INCLUDE_ASM("object/animnode", makeAnimMats__9cAnimNodePC8t4MatrixP8t4Matrix);
#ifdef SKIP_ASM
// Builds every mesh's matrix: its parent mesh's (or root, for the top meshes) times its own, with the translation
// scaled by the instance's scale. An animated mesh uses its next animation frame's matrix instead of the model's.
void cAnimNode::makeAnimMats(const t4Matrix* root, t4Matrix* animMats)
{
    const t4Matrix* top = root; // the top meshes' parent (a copy, which gives retail's stack slots)
    tModelRecord* model = Instance->m_Model.m_pModel;
    float s = Instance->m_fScale;
    tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    t4Vector scale;
    scale.Vector.X = s;
    scale.Vector.Y = s;
    scale.Vector.Z = s;
    scale.Vector.W = 1.0f;
    int frame = 0;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->m_MeshAnim.m_pAnim) {
            if (mesh->m_iParentID != -1) {
                animMats[i] = animscalemult(animMats[mesh->m_iParentID], *getFrameMat(frame++), scale);
            } else {
                animMats[i] = animscalemult(*top, *getFrameMat(frame++), scale);
            }
        } else {
            if (mesh->m_iParentID != -1) {
                animMats[i] = animscalemult(animMats[mesh->m_iParentID], *mesh->m_MeshMatrix.m_pMatrix, scale);
            } else {
                animMats[i] = animscalemult(*top, *mesh->m_MeshMatrix.m_pMatrix, scale);
            }
        }
    }
}
#endif

INCLUDE_ASM("object/animnode", getFrameMat__C9cAnimNodei);
#ifdef SKIP_ASM
// The matrix of an animation frame, or the identity when the node has no frames (PSP name).
const t4Matrix* cAnimNode::getFrameMat(int animmat) const
{
    if (!AnimFrames) {
        return &t4Matrix::Identity;
    }
    return &AnimFrames[animmat].FrameMatrix;
}
#endif

INCLUDE_ASM("object/animnode", cacheFrame__9cAnimNode);
#ifdef SKIP_ASM
// Evaluates every mesh's animation at the cached time.
void cAnimNode::cacheFrame()
{
    if (AnimFrames) {
        for (int i = 0; i < NumAnimMeshes; i++) {
            AnimFrames[i].update(CacheTime);
        }
    }
    MeshVelocityDirty = true;
}
#endif

INCLUDE_ASM("object/animnode", writeToReplayFrame__9cAnimNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cMoveNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cAnimNodeState*>(this)), sizeof(cAnimNodeState));
    // The PSP build writes a hashed section tag here; the PS2 build writes the word without setting it.
    int tag;
    data->write(reinterpret_cast<const char*>(&tag), sizeof(tag));
}
#endif

INCLUDE_ASM("object/animnode", setAnimMeshCache__9cAnimNode);
#ifdef SKIP_ASM
// Makes an animation frame for every mesh of the model that is animated.
void cAnimNode::setAnimMeshCache()
{
    tModelRecord* model = Instance->m_Model.m_pModel;
    tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    NumAnimMeshes = 0;
    int i;
    for (i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->m_MeshAnim.m_pAnim) {
            NumAnimMeshes++;
        }
    }
    if (NumAnimMeshes) {
        cMeshAnimFrame*& animFrames = AnimFrames; // retail takes the members' addresses before allocating
        animFrames = new ("IntersectInfo", 0x20000000, 0) cMeshAnimFrame[NumAnimMeshes];
    } else {
        AnimFrames = 0;
    }
    tMeshVelocity*& meshVelocity = MeshVelocity;
    meshVelocity = new ("MeshVelocity", 0x20000000, 0) tMeshVelocity[model->m_iNumMeshes];
    int frame = 0;
    mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    for (i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->m_MeshAnim.m_pAnim) {
            AnimFrames[frame++].setAnimRecord(mesh->m_MeshAnim.m_pAnim);
        }
    }
}
#endif

INCLUDE_RODATA("object/animnode", D_0048E860);

INCLUDE_RODATA("object/animnode", D_0048E870);

INCLUDE_ASM("object/animnode", calcPosition__9cAnimNodeP15tInstanceRecordiR8t4Vector);
#ifdef SKIP_ASM
// A mesh's world position: from the node's own matrices, or built for another instance.
void cAnimNode::calcPosition(tInstanceRecord* inst, int mesh, t4Vector& pos)
{
    t4Vector offset;
    if (inst == Instance) {
        pos = offset = static_cast<const t4Vector&>(getAnimMat(mesh)->Rows.Offset);
    } else {
        t4Matrix mats[24];
        makeAnimMats(&inst->m_fmTransform, mats);
        pos = offset = static_cast<const t4Vector&>(mats[mesh].Rows.Offset);
    }
}
#endif

INCLUDE_ASM("object/animnode", updateIntersectInfo__9cAnimNodeR14tIntersectInfo);
#ifdef SKIP_ASM
// Adds the hit mesh's velocity at the contact point to the hit information.
void cAnimNode::updateIntersectInfo(tIntersectInfo& intInfo)
{
    cMoveNode::updateIntersectInfo(intInfo);
    int mesh = intInfo.Mesh;
    if (mesh >= 0) {
        if (MeshVelocityDirty) {
            updateMeshVelocity();
        }
        t4Vector position;
        calcPosition(intInfo.Inst, mesh, position);
        t4Vector arm = intInfo.Ipos - position;
        t4Vector angVel = MeshVelocity[mesh].AngVel;
        t4Vector velocity = MeshVelocity[mesh].Vel + arm % MeshVelocity[mesh].AngVel;
        intInfo.Ivel += velocity;
        intInfo.Iangvel += angVel;
    }
}
#endif

INCLUDE_ASM("object/animnode", updateMeshVelocity__9cAnimNode);
#ifdef SKIP_ASM
// Each mesh's linear and angular velocity in world space, from its animation's derivative and its parent's motion.
void cAnimNode::updateMeshVelocity()
{
    if (isRootTransformDirty()) {
        updateRootTransform();
    }
    tModelRecord* model = Instance->m_Model.m_pModel;
    tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    int frame = 0;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        MeshVelocity[i].Vel = t4Vector::Zero;
        MeshVelocity[i].AngVel = t4Vector::Zero;
        if (mesh->m_MeshAnim.m_pAnim) {
            cMeshAnimFrame* animFrame = &AnimFrames[frame++];
            float speed = getAnimSpeed();
            t4Vector pos;
            t4Vector rot;
            t4Vector angles;
            animFrame->getDeriv(CacheTime, pos, rot);
            animFrame->getAngles(angles);
            pos *= speed * cAppMan::getAppMan()->getTimerHz();
            rot *= speed * cAppMan::getAppMan()->getTimerHz() * deg2rad(1.0f);
            t4Matrix deriv;
            deriv.makeAnimDerivMat(t3Vector(angles));
            rot = deriv * rot;
            pos = AnimMats[i] * pos;
            rot = AnimMats[i] * rot;
            if (mesh->m_iParentID >= 0) {
                t4Vector offset = AnimMats[i].getOffset() - AnimMats[mesh->m_iParentID].getOffset();
                rot += MeshVelocity[mesh->m_iParentID].AngVel;
                pos += MeshVelocity[mesh->m_iParentID].Vel + offset % MeshVelocity[mesh->m_iParentID].AngVel;
            }
            MeshVelocity[i].Vel = pos;
            MeshVelocity[i].AngVel += rot;
        }
    }
    MeshVelocityDirty = false;
}
#endif

INCLUDE_ASM("object/animnode", frameUpdate__9cAnimNode);
#ifdef SKIP_ASM
// Runs the instance's frame update script; false once the script has replaced this node.
bool cAnimNode::frameUpdate()
{
    cObjectInterface::runFrameUpdateScript(Instance);
    return Instance->m_pActiveNode == this;
}
#endif

INCLUDE_ASM("object/animnode", frameUpdateEvent__9cAnimNodef);
#ifdef SKIP_ASM
// Whether the frame is inside the node's frame range, which wraps when the start is past the end. A start of
// 1e10 means there is no range.
int cAnimNode::frameUpdateEvent(float frame)
{
    if (FrameStart != 1e10f) {
        if (FrameStart < FrameEnd) {
            if (FrameStart <= frame && frame < FrameEnd) {
                return 1;
            }
        } else {
            if (FrameEnd <= frame && frame < FrameStart) {
                return 1;
            }
        }
    }
    return 0;
}
#endif

