#include "common.h"
#include "bx/memman.h"
#include "object/floatingnode.h"
#include "intersect/intersectinfo.h"
#include "eamath.h"
#include "bx/appman.h"
#include "world/chunkresolve.h"
#include "intersect/bxnash.h"
#include "util/objectinterface.h"
#include "bx/replayframe.h"
#include "wscript/wscriptargs.h"

INCLUDE_ASM("object/floatingnode", __13cFloatingNodeiP15tInstanceRecordP17tMakeFloatingData);
#ifdef SKIP_ASM
cFloatingNode::cFloatingNode(const int bucket, tInstanceRecord* pInst, tMakeFloatingData* tdata)
    : cMoveNode(bucket, ATYPE_FLOATING, pInst)
{
    ZSpring = tdata->LSpring;
    ZDamp = tdata->LDamp;
    ForceScale = tdata->ForceScale;
    ASpring = tdata->ASpring;
    ADamp = tdata->ADamp;
    TorqueScale = tdata->TorqueScale * 0.000001f;
    t4Vector offset = Instance->m_fmTransform.getOffset();
    OX = 0.0f;
    WX = 0.0f;
    TX = 0.0f;
    OY = 0.0f;
    WY = 0.0f;
    TY = 0.0f;
    Vel = 0.0f;
    Force = 0.0f;
    Info = 0;
    Zo = offset.Vector.Z;
    Z = offset.Vector.Z;
    initInfo();
    AnimMats = new ("FloatingMats", 0x20000000, 0) t4Matrix[Instance->m_Model.m_pModel->m_iNumMeshes];
    setRootTransformDirty();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/floatingnode", __13cFloatingNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFloatingNode::cFloatingNode(const int bucket, cBxReplayFrame* data)
    : cMoveNode(bucket, data)
{
    Info = 0;
    int hasInfo;
    data->read(reinterpret_cast<char*>(&hasInfo), sizeof(hasInfo));
    if (hasInfo) {
        initInfo();
    }
    data->read(reinterpret_cast<char*>(static_cast<cFloatingNodeState*>(this)), sizeof(cFloatingNodeState));
    AnimMats = new ("FloatingMats", 0x20000000, 0) t4Matrix[Instance->m_Model.m_pModel->m_iNumMeshes];
    setRootTransformDirty();
}
#endif

INCLUDE_ASM("object/floatingnode", _$_13cFloatingNode);
#ifdef SKIP_ASM
cFloatingNode::~cFloatingNode()
{
    restoreOverlapSystem();
    delete AnimMats;
}
#endif

INCLUDE_ASM("object/floatingnode", initInfo__13cFloatingNode);
#ifdef SKIP_ASM
void cFloatingNode::initInfo()
{
    Info = new ("FloatingBoundBox", 0x20000000, 0) tFloatBoundBoxInfo;
    getBoundBoxInfo(Info->BoundBox, Info->Radius);
}
#endif

INCLUDE_RODATA("object/floatingnode", D_0048E880);

INCLUDE_RODATA("object/floatingnode", D_0048E890);

INCLUDE_ASM("object/floatingnode", purgeInfo__13cFloatingNode);
#ifdef SKIP_ASM
void cFloatingNode::purgeInfo()
{
    if (Info != 0) {
        delete Info;
        Info = 0;
    }
}
#endif

INCLUDE_ASM("object/floatingnode", updateOverlapSystem__13cFloatingNode);
#ifdef SKIP_ASM
void cFloatingNode::updateOverlapSystem()
{
    if (Info != 0) {
        tBoundBox box;
        tBoundBox oldBox = Info->BoundBox;
        float radius = Info->Radius;
        t4Vector extent;
        extent.Vector.X = radius;
        extent.Vector.Y = radius;
        extent.Vector.Z = radius;
        extent.Vector.W = 0.0f;
        box.MinPoint = getRootTransform()->getOffset() - extent;
        box.MaxPoint = getRootTransform()->getOffset() + extent;
        Info->BoundBox = box;
        nash::Node* node = reinterpret_cast<nash::Node*>(Instance); // starts with the node's links
        cObjectInterface::getNash()->movenode(nash::instance, node, box, oldBox);
    } else {
        cMoveNode::updateOverlapSystem();
    }
}
#endif

INCLUDE_ASM("object/floatingnode", restoreOverlapSystem__13cFloatingNode);
#ifdef SKIP_ASM
void cFloatingNode::restoreOverlapSystem()
{
    if (Info != 0) {
        tBoundBox box;
        tBoundBox oldBox = Info->BoundBox;
        t4Vector point;
        point.Vector.X = Instance->m_fvMin.Vector.X;
        point.Vector.Y = Instance->m_fvMin.Vector.Y;
        point.Vector.Z = Instance->m_fvMin.Vector.Z;
        point.Vector.W = 1.0f;
        box.MinPoint = point;
        point.Vector.X = Instance->m_fvMax.Vector.X;
        point.Vector.Y = Instance->m_fvMax.Vector.Y;
        point.Vector.Z = Instance->m_fvMax.Vector.Z;
        box.MaxPoint = point;
        Info->BoundBox = box;
        nash::Node* node = reinterpret_cast<nash::Node*>(Instance); // starts with the node's links
        cObjectInterface::getNash()->movenode(nash::instance, node, box, oldBox);
        purgeInfo();
    } else {
        cMoveNode::restoreOverlapSystem();
    }
}
#endif

INCLUDE_ASM("object/floatingnode", makeAnimMats__13cFloatingNodePC8t4MatrixP8t4Matrix);
#ifdef SKIP_ASM
// As cInstanceNode::makeAnimMats, with the floating motion applied to the root.
void cFloatingNode::makeAnimMats(const t4Matrix* root, t4Matrix* animMats)
{
    t4Matrix anim;
    t4Vector offset = root->getOffset();
    t3Vector pos(0.0f, 0.0f, Z - offset.Vector.Z);
    t3Vector rot(OX, OY, 0.0f);
    anim.makeAnimMat(pos, rot);
    tModelRecord* model = Instance->m_Model.m_pModel;
    tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    float s = Instance->m_fScale;
    t4Vector scale;
    scale.Vector.X = s;
    scale.Vector.Y = s;
    scale.Vector.Z = s;
    scale.Vector.W = 1.0f;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->m_iParentID != -1) {
            animMats[i] = animscalemult(animMats[mesh->m_iParentID], *mesh->m_MeshMatrix.m_pMatrix, scale);
        } else {
            animMats[i] = animscalemult(anim * *root, *mesh->m_MeshMatrix.m_pMatrix, scale);
        }
    }
    resetRootTransformDirty();
}
#endif

INCLUDE_ASM("object/floatingnode", applyForce__13cFloatingNodeRC14tIntersectInfoRC8t4Vector);
#ifdef SKIP_ASM
void cFloatingNode::applyForce(const tIntersectInfo& intInfo, const t4Vector& force)
{
    const t4Matrix* root = getRootTransform();
    t4Vector arm = intInfo.Ipos - root->getOffset();
    t4Vector xAxis = *root * t4Vector::XAxis;
    t4Vector yAxis = *root * t4Vector::YAxis;
    Force += force * intInfo.Inorm;
    t4Vector torque = force % arm;
    TX += torque * xAxis;
    TY += torque * yAxis;
}
#endif

INCLUDE_ASM("object/floatingnode", updateIntersectInfo__13cFloatingNodeR14tIntersectInfo);
#ifdef SKIP_ASM
void cFloatingNode::updateIntersectInfo(tIntersectInfo& intInfo)
{
    cMoveNode::updateIntersectInfo(intInfo);
    const t4Matrix* root = getRootTransform();
    t4Vector arm = intInfo.Ipos - root->getOffset();
    t4Vector xAxis = *root * t4Vector::XAxis;
    t4Vector yAxis = *root * t4Vector::YAxis;
    t4Vector angVel = xAxis * WX + yAxis * WY;
    t4Vector velocity = t4Vector(0.0f, 0.0f, Vel, 0.0f) + arm % angVel;
    intInfo.Ivel += velocity;
    intInfo.Iangvel += angVel;
}
#endif

INCLUDE_ASM("object/floatingnode", updateNode__13cFloatingNode);
#ifdef SKIP_ASM
// One timer step of the float: the height bobs on a spring towards its rest height and the two tilts spring back
// to level, each pushed by the force and torque gathered since the last step; the tilts stay within 80 degrees.
bool cFloatingNode::updateNode()
{
    float dt = 1.0f / (float)cAppMan::TheAppMan->getTimerHz();
    float zAccel = -ZSpring * (Z - Zo) + ForceScale * Force + -ZDamp * Vel;
    Z += Vel * dt;
    Vel += zAccel * dt;
    float xAccel = -ASpring * OX + TorqueScale * TX + -ADamp * WX;
    OX += WX * dt;
    WX += xAccel * dt;
    float yAccel = -ASpring * OY + TorqueScale * TY + -ADamp * WY;
    OY += WY * dt;
    WY += yAccel * dt;
    OX = bracket(-1.3962635f, OX, 1.3962635f); // 80 degrees
    OY = bracket(-1.3962635f, OY, 1.3962635f);
    Force = 0.0f;
    TX = 0.0f;
    TY = 0.0f;
    setRootTransformDirty();
    return true;
}
#endif

INCLUDE_ASM("object/floatingnode", writeToReplayFrame__13cFloatingNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Whether the node has its bound-box info, then its state.
void cFloatingNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cMoveNode::writeToReplayFrame(data);
    int hasInfo = Info != 0;
    data->write(reinterpret_cast<const char*>(&hasInfo), sizeof(hasInfo));
    data->write(reinterpret_cast<const char*>(static_cast<cFloatingNodeState*>(this)), sizeof(cFloatingNodeState));
}
#endif

