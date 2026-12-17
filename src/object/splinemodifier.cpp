#include "common.h"
#include "object/splinemodifier.h"
#include "object/movenode.h"
#include "replay/frameptr.h"
#include "util/objectinterface.h"
#include "bx/memman.h"
#include "object/instancenode.h"
#include "realmem.h"
#include "intersect/bxnash.h"
#include "eamath.h"
#include "render/graphicsman.h"
#include "intersect/intersectinfo.h"
#include "bx/bxutil.h"

INCLUDE_ASM("object/splinemodifier", __15cSplineModifierRC14tAddSplineData);
#ifdef SKIP_ASM
cSplineModifier::cSplineModifier(const tAddSplineData& sdata)
{
    Spline.SplineId.m_uiRID = 0xFFFFFFFF;
    Spline.Seg = 0;
    Spline.SegNum = 0;
    Spline.Length = 0.0f;
    State.Radius = 0.0f;
    State.SequenceType = sdata.Sequence;
    State.OrientType = sdata.Orient;
    State.HeadTweak = deg2rad(sdata.Heading);
    State.Force = sdata.Force * 100.0f;
    State.ForceTime = sdata.ForceTime;
    Spline.init(sdata.SplineId);
    setSpeed(sdata.Speed);
    if (sdata.Speed >= 0.0f) {
        State.OffsetDistance = 0.0f;
    } else {
        State.OffsetDistance = Spline.getLength();
    }
    State.Start = sdata.Start != 0;
    State.Complete = false;
    if (sdata.StartDistance != 0.0f) {
        State.OffsetDistance = sdata.StartDistance;
    }
    State.OffsetDistance += AIfrand(-1.0f, 1.0f) * sdata.RandomDistance;
    if (State.OffsetDistance < 0.0f || State.OffsetDistance > Spline.getLength()) {
        State.OffsetDistance = 0.0f;
    }
    Dir = t4Vector::Zero;
    DDir = t4Vector::Zero;
    State.RootTransformDirty = true;
    X2 = 0.0f;
    Y2 = 0.0f;
}
#endif

INCLUDE_ASM("object/splinemodifier", __15cSplineModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
cSplineModifier::cSplineModifier(cBxReplayFrame* data)
{
    Spline.SplineId.m_uiRID = 0xFFFFFFFF;
    Spline.Seg = 0;
    Spline.SegNum = 0;
    Spline.Length = 0.0f;
    cSpline* spline = &Spline;
    data->read(reinterpret_cast<char*>(&State), sizeof(State));
    spline->readFromReplayFrame(data);
    Dir = t4Vector::Zero;
    DDir = t4Vector::Zero;
    X2 = 0.0f;
    Y2 = 0.0f;
    State.RootTransformDirty = true;
}
#endif

INCLUDE_ASM("object/splinemodifier", setSpeed__15cSplineModifierf);
#ifdef SKIP_ASM
// The speed is given in km/h and kept in cm/s.
void cSplineModifier::setSpeed(float speed)
{
    State.Velocity = speed * (1000.0f / 36.0f);
}
#endif

INCLUDE_ASM("object/splinemodifier", update__15cSplineModifier);
#ifdef SKIP_ASM
// Moves along the spline. What happens at either end depends on the sequence type: 0 stops there, 2 bounces,
// 4 stops, and any other type wraps round (at the start, 4 stops at 0 like 0).
void cSplineModifier::update()
{
    if (State.ForceTime > 0.0f) {
        State.ForceTime -= cObjectInterface::getUpdateTime();
        State.Velocity += State.Force * cObjectInterface::getUpdateTime();
    }
    if (State.Start && !State.Complete) {
        State.OffsetDistance += State.Velocity * cObjectInterface::getUpdateTime();
        if (State.OffsetDistance < 0.0f) {
            if (State.SequenceType == 0) {
                State.OffsetDistance = 0.0f;
                State.Velocity = -State.Velocity;
                State.Complete = true;
                State.Start = false;
            } else if (State.SequenceType == 2) {
                State.Velocity = -State.Velocity;
                State.OffsetDistance = -State.OffsetDistance;
            } else if (State.SequenceType == 4) {
                State.OffsetDistance = 0.0f;
                State.Velocity = -State.Velocity;
                State.Complete = true;
                State.Start = false;
            } else {
                State.OffsetDistance += Spline.Length;
            }
        } else if (State.OffsetDistance >= Spline.Length) {
            if (State.SequenceType == 0) {
                State.OffsetDistance = Spline.Length - 0.1f;
                State.Velocity = -State.Velocity;
                State.Complete = true;
                State.Start = false;
            } else if (State.SequenceType == 2) {
                State.Velocity = -State.Velocity;
                State.OffsetDistance = State.OffsetDistance - (State.OffsetDistance - (Spline.Length - 0.1f));
            } else if (State.SequenceType == 4) {
                State.OffsetDistance = Spline.Length - 0.1f;
                State.Velocity = -State.Velocity;
                State.Complete = true;
                State.Start = false;
            } else {
                State.OffsetDistance -= Spline.Length;
            }
        }
        State.RootTransformDirty = true;
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", updateRootTransform__15cSplineModifier);
#ifdef SKIP_ASM
// Places the instance at its distance along the spline. Orient type 2 or 3 turns it to face along the spline
// (yaw) and 1 or 3 tilts it to the spline's slope (pitch); HeadTweak then turns it about the up axis.
void cSplineModifier::updateRootTransform()
{
    float roll = 0.0f;
    float pitch = 0.0f;
    float yaw = 0.0f;
    Spline.getPos(State.OffsetDistance, Pos, Dir, DDir);
    X2 = Dir.Vector.X * Dir.Vector.X;
    Y2 = Dir.Vector.Y * Dir.Vector.Y;
    t4Vector dir = !Dir;
    if (State.OrientType == 2 || State.OrientType == 3) {
        yaw = pitch - EA::Math::fATan2(dir.Vector.Y, dir.Vector.X);
    }
    if (State.OrientType == 1 || State.OrientType == 3) {
        pitch += EA::Math::fATan2(Dir.Vector.Z, EA::Math::fSqrt(X2 + Y2));
    }
    t3Vector rot(roll, pitch, yaw);
    t3Vector pos;
    pos = Pos;
    Transform.makeAnimMat(pos, rot);
    cSplineModifierState& state = State;
    if (state.HeadTweak != 0.0f) {
        t4Matrix tweak;
        tweak.setRotation(t4Vector::ZAxis, state.HeadTweak);
        Transform = tweak * Transform;
    }
    State.RootTransformDirty = false;
}
#endif

INCLUDE_ASM("object/splinemodifier", updateIntersectInfo__15cSplineModifierR14tIntersectInfo);
#ifdef SKIP_ASM
// 99.08%: one vector copy pair in the other order (see docs/problematic_functions.md).
// Adds the motion of the spline at the hit point to the hit's velocity and spin.
void cSplineModifier::updateIntersectInfo(tIntersectInfo& intInfo)
{
    cSplineModifierState& state = State;
    if (state.Start && !state.Complete) {
        float pitch, yaw;
        yaw = pitch = 0.0f;
        if (EA::Math::fAbs(Dir.Vector.X) > 0.00001f) {
            yaw = -X2 / (X2 + Y2);
            yaw *= DDir.Vector.Y / Dir.Vector.X - Dir.Vector.Y * DDir.Vector.X / X2;
            pitch = 1.0f / EA::Math::fSqrt(X2 + Y2) * (DDir.Vector.Z - Dir.Vector.Z * (DDir.Vector.X + DDir.Vector.Y) / (X2 + Y2));
        }
        t4Vector velocity = !Dir * state.Velocity;
        t4Vector angVel;
        angVel.Vector.X = 0.0f;
        angVel.Vector.Z = yaw * State.Velocity;
        angVel.Vector.Y = pitch * State.Velocity;
        angVel.Vector.W = 0.0f;
        angVel = Transform * angVel;
        t4Vector offset = intInfo.Ipos - Pos;
        intInfo.Ivel += velocity + offset % angVel;
        intInfo.Iangvel += angVel;
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", signal__15cSplineModifierif);
#ifdef SKIP_ASM
// Signal 400 sets the speed, 401 restarts the spline, 402 reverses the direction; each one restarts it.
void cSplineModifier::signal(int signal, float arg)
{
    if (signal == 400) {
        setSpeed(arg);
        State.Complete = false;
        State.Start = true;
    } else if (signal == 401) {
        State.Complete = false;
        State.Start = true;
    } else if (signal == 402) {
        State.Velocity = -State.Velocity;
        State.Complete = false;
        State.Start = true;
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", writeToReplayFrame__15cSplineModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSplineModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(&State), sizeof(State));
    Spline.writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/splinemodifier", __20cMultiSplineModifierRC19tAddMultiSplineDataP15tInstanceRecord);
#ifdef SKIP_ASM
cMultiSplineModifier::cMultiSplineModifier(const tAddMultiSplineData& sdata, tInstanceRecord* inst)
{
    Instance = inst;
    Spline.SplineId.m_uiRID = 0xFFFFFFFF;
    Spline.Seg = 0;
    Spline.SegNum = 0;
    Spline.Length = 0.0f;
    Radius = 0.0f;
    NumModels = sdata.NumModels;
    OrientType = sdata.Orient;
    HeadTweak = deg2rad(sdata.Heading);
    Spline.init(sdata.SplineId);
    setSpeed(sdata.Speed);
    // Backwards movement starts at the far end.
    if (sdata.Speed >= 0.0f) {
        OffsetDistance = 0.0f;
    } else {
        OffsetDistance = Spline.Length;
    }
    DrawPath = sdata.DrawSpline != 0;
    Colour = tARGB(sdata.ColourA, sdata.ColourR, sdata.ColourG, sdata.ColourB);
    if (sdata.StartDistance != 0.0f) {
        OffsetDistance = sdata.StartDistance;
    }
    if (OffsetDistance < 0.0f || OffsetDistance > Spline.Length) {
        OffsetDistance = 0.0f;
    }
    allocNodes();
    allocInstances();
    setupNodes();
    updateNodes();
    setupOverlapSystem();
    if (Instance->m_iFlags & 0x100) {
        FocusCount = 1;
    } else {
        FocusCount = 0;
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", __20cMultiSplineModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// Rebuilds the modifier from a replay, allocating the copies under their saved IDs.
cMultiSplineModifier::cMultiSplineModifier(cBxReplayFrame* data)
{
    Spline.SplineId.m_uiRID = 0xFFFFFFFF;
    Spline.Seg = 0;
    Spline.SegNum = 0;
    Spline.Length = 0.0f;
    cSpline* spline = &Spline;
    data->read(reinterpret_cast<char*>(&NumModels), 0x34); // the saved state: NumModels to FocusCount's start
    spline->readFromReplayFrame(data);
    Instance = data->readReplayInstance();
    allocNodes();
    // Through an unsigned local, retail's one lui/ori constant serves this and SplineId.
    unsigned int invalid = 0xFFFFFFFF;
    tResourceID id;
    id.m_uiRID = invalid;
    for (int i = 0; i < NumModels; i++) {
        data->read(reinterpret_cast<char*>(&id), sizeof(id));
        NodeInst[i] = cObjectInterface::getInstanceMan()->allocInstance(id);
    }
    setupNodes();
    setupOverlapSystem();
    RootTransformDirty = true;
}
#endif

INCLUDE_ASM("object/splinemodifier", _$_20cMultiSplineModifier);
#ifdef SKIP_ASM
// Takes the copies out of the collision octree, then frees their instances and the per-copy arrays.
cMultiSplineModifier::~cMultiSplineModifier()
{
    restoreOverlapSystem();
    if (AnimMats) {
        delete[] AnimMats;
    }
    if (Nodes) {
        delete[] Nodes;
    }
    for (int i = 0; i < NumModels; i++) {
        cObjectInterface::getInstanceMan()->freeInstance(NodeInst[i]);
    }
    if (NodeInst) {
        delete[] NodeInst;
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", allocNodes__20cMultiSplineModifier);
#ifdef SKIP_ASM
void cMultiSplineModifier::allocNodes()
{
    t4Matrix*& animMats = AnimMats; // retail takes the member's address before the allocation
    animMats = new ("MultiAnimMats", 0x20000000, 0) t4Matrix[Instance->m_Model.m_pModel->m_iNumMeshes];
    tMultiNode*& nodes = Nodes;
    nodes = new ("MultiNodes", 0xA0000000, 0) tMultiNode[NumModels];
    NodeInst = new ("NodeInsts", 0x20000000, 0) tInstanceRecord*[NumModels];
}
#endif

INCLUDE_ASM("object/splinemodifier", allocInstances__20cMultiSplineModifier);
#ifdef SKIP_ASM
void cMultiSplineModifier::allocInstances()
{
    for (int i = 0; i < NumModels; i++) {
        NodeInst[i] = cObjectInterface::getInstanceMan()->allocInstance();
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", setupNodes__20cMultiSplineModifier);
#ifdef SKIP_ASM
// Makes every model a copy of the source instance. The first record keeps its own resource ID.
void cMultiSplineModifier::setupNodes()
{
    tResourceID id = NodeInst[0]->m_RID;
    MEM_copy(NodeInst[0], Instance, sizeof(tInstanceRecord));
    NodeInst[0]->m_RID = id;
    for (int i = 1; i < NumModels; i++) {
        cObjectInterface::getInstanceMan()->copyInstance(NodeInst[i], Instance);
        NodeInst[i]->m_iFlags = (NodeInst[i]->m_iFlags & ~0x40u) | 0x20;
        NodeInst[i]->m_iFlags &= ~0x100u;
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", setSpeed__20cMultiSplineModifierf);
#ifdef SKIP_ASM
// speed is in km/h; Velocity is in cm/s.
void cMultiSplineModifier::setSpeed(float speed)
{
    Velocity = speed * (100.0f / 3.6f);
}
#endif

INCLUDE_ASM("object/splinemodifier", update__20cMultiSplineModifier);
#ifdef SKIP_ASM
// Moves the models along the spline, wrapping at either end.
void cMultiSplineModifier::update()
{
    OffsetDistance += Velocity * cObjectInterface::getUpdateTime();
    if (OffsetDistance < 0.0f) {
        OffsetDistance += Spline.getLength();
    } else if (OffsetDistance >= Spline.getLength()) {
        OffsetDistance -= Spline.getLength();
    }
    RootTransformDirty = true;
}
#endif

INCLUDE_ASM("object/splinemodifier", updateRootTransform__20cMultiSplineModifier);
#ifdef SKIP_ASM
void cMultiSplineModifier::updateRootTransform()
{
    updateNodes();
}
#endif

INCLUDE_ASM("object/splinemodifier", setupOverlapSystem__20cMultiSplineModifier);
#ifdef SKIP_ASM
// 97.96%, see docs/problematic_functions.md: retail increments the loop counter one instruction earlier.
// Adds every copy but the first to the collision tree, with a box of the model's radius around it.
void cMultiSplineModifier::setupOverlapSystem()
{
    tBoundBox box;
    Instance->m_pActiveNode->getBoundBoxInfo(box, Radius);
    const cMultiSplineModifierState* state = this;
    for (int i = 1; i < NumModels; i++) {
        t4Vector extent(state->Radius, state->Radius, state->Radius, 0.0f);
        Nodes[i].BoundBox.MinPoint = NodeInst[i]->m_fmTransform.getOffset() - extent;
        Nodes[i].BoundBox.MaxPoint = NodeInst[i]->m_fmTransform.getOffset() + extent;
        nash::Node* node = reinterpret_cast<nash::Node*>(NodeInst[i]);
        cObjectInterface::getNash()->addnode(nash::instance, node, Nodes[i].BoundBox);
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", restoreOverlapSystem__20cMultiSplineModifier);
#ifdef SKIP_ASM
// Takes every copy but the first out of the collision tree.
void cMultiSplineModifier::restoreOverlapSystem()
{
    for (int i = 1; i < NumModels; i++) {
        nash::Node* node = reinterpret_cast<nash::Node*>(NodeInst[i]);
        cObjectInterface::getNash()->remnode(nash::instance, node, Nodes[i].BoundBox);
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", updateOverlapSystem__20cMultiSplineModifier);
#ifdef SKIP_ASM
// Fits every copy but the first with a box of the model's radius around it, and moves it to match in the
// collision tree.
// 94.55%: three instructions are scheduled differently (docs/problematic_functions.md).
void cMultiSplineModifier::updateOverlapSystem()
{
    if (RootTransformDirty) {
        updateRootTransform();
    }
    for (int i = 1; i < NumModels; i++) {
        tBoundBox oldBox = Nodes[i].BoundBox;
        float radius = Radius;
        t4Vector extent;
        extent.Vector.X = radius;
        extent.Vector.Y = radius;
        extent.Vector.Z = radius;
        extent.Vector.W = 0.0f;
        Nodes[i].BoundBox.MinPoint = NodeInst[i]->m_fmTransform.getOffset() - extent;
        Nodes[i].BoundBox.MaxPoint = NodeInst[i]->m_fmTransform.getOffset() + extent;
        nash::Node* node = reinterpret_cast<nash::Node*>(NodeInst[i]); // starts with the node's links
        cObjectInterface::getNash()->movenode(nash::instance, node, Nodes[i].BoundBox, oldBox);
        NodeInst[i]->m_fvMin = Nodes[i].BoundBox.MinPoint;
        NodeInst[i]->m_fvMax = Nodes[i].BoundBox.MaxPoint;
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", incFocusCount__20cMultiSplineModifierP15tInstanceRecord);
#ifdef SKIP_ASM
int cMultiSplineModifier::incFocusCount(tInstanceRecord* inst)
{
    return ++FocusCount;
}
#endif

INCLUDE_ASM("object/splinemodifier", decFocusCount__20cMultiSplineModifierP15tInstanceRecord);
#ifdef SKIP_ASM
int cMultiSplineModifier::decFocusCount(tInstanceRecord* inst)
{
    return --FocusCount;
}
#endif

INCLUDE_ASM("object/splinemodifier", getRootTransform__20cMultiSplineModifierP15tInstanceRecord);
#ifdef SKIP_ASM
// The modifier's own instance takes its node's root transform; the other instances keep their placed one.
const t4Matrix* cMultiSplineModifier::getRootTransform(tInstanceRecord* inst)
{
    if (RootTransformDirty) {
        updateRootTransform();
    }
    if (inst == Instance) {
        return inst->m_pActiveNode->getRootTransform();
    }
    return &inst->m_fmTransform;
}
#endif

INCLUDE_ASM("object/splinemodifier", getAnimMats__20cMultiSplineModifierP15tInstanceRecord);
#ifdef SKIP_ASM
// The modifier's own instance uses its node's animation matrices, if it has any; for the other instances the
// node makes them from the instance's transform.
const t4Matrix* cMultiSplineModifier::getAnimMats(tInstanceRecord* inst)
{
    if (inst == Instance) {
        if (Instance->m_pActiveNode->hasAnimMats()) {
            return Instance->m_pActiveNode->getAnimMats();
        }
        return 0;
    }
    Instance->m_pActiveNode->makeAnimMats(&inst->m_fmTransform, AnimMats);
    return AnimMats;
}
#endif

INCLUDE_ASM("object/splinemodifier", postUpdate__20cMultiSplineModifier);
#ifdef SKIP_ASM
// The instance's active node is always this modifier's cMoveNode.
void cMultiSplineModifier::postUpdate()
{
    static_cast<cMoveNode*>(Instance->m_pActiveNode)->updateRootTransform();
}
#endif

INCLUDE_ASM("object/splinemodifier", updateNodes__20cMultiSplineModifier);
#ifdef SKIP_ASM
// Spaces the models evenly along the spline from OffsetDistance and places each one's instance there, oriented
// like cSplineModifier::updateRootTransform.
void cMultiSplineModifier::updateNodes()
{
    float distance[256];
    float spacing = Spline.getLength() / NumModels;
    distance[0] = OffsetDistance;
    for (int i = 1; i < NumModels; i++) {
        distance[i] = distance[i - 1] + spacing;
    }
    for (int i = 0; i < NumModels; i++) {
        if (distance[i] < 0.0f) {
            distance[i] += Spline.getLength();
        } else if (distance[i] >= Spline.getLength()) {
            distance[i] -= Spline.getLength();
        }
    }
    cMultiSplineModifierState& state = *this;
    t4Matrix tweak;
    if (HeadTweak != 0.0f) {
        tweak.setRotation(t4Vector::ZAxis, state.HeadTweak);
    }
    tMultiNode* node = Nodes;
    for (int i = 0; i < NumModels; i++, node++) {
        float roll = 0.0f;
        float pitch = 0.0f;
        float yaw = 0.0f;
        Spline.getPos(distance[i], node->Pos, node->Dir, node->DDir);
        node->X2 = node->Dir.Vector.X * node->Dir.Vector.X;
        node->Y2 = node->Dir.Vector.Y * node->Dir.Vector.Y;
        if (OrientType == 2 || OrientType == 3) {
            yaw = pitch - EA::Math::fATan2(node->Dir.Vector.Y, node->Dir.Vector.X);
        }
        if (OrientType == 1 || OrientType == 3) {
            pitch += EA::Math::fATan2(node->Dir.Vector.Z, EA::Math::fSqrt(node->X2 + node->Y2));
        }
        t3Vector rot(roll, pitch, yaw);
        t4Matrix& mat = NodeInst[i]->m_fmTransform;
        mat.makeAnimMat(reinterpret_cast<const t3Vector&>(node->Pos), rot);
        if (HeadTweak != 0.0f) {
            mat = tweak * mat;
        }
    }
    RootTransformDirty = false;
}
#endif

INCLUDE_ASM("object/splinemodifier", updateIntersectInfo__20cMultiSplineModifierR14tIntersectInfo);
#ifdef SKIP_ASM
// 99.98%: one vector copy pair in the other order (see docs/problematic_functions.md).
// Adds the motion of the copy that was hit (found by its instance) to the hit's velocity and spin, the same way
// as cSplineModifier::updateIntersectInfo.
void cMultiSplineModifier::updateIntersectInfo(tIntersectInfo& intInfo)
{
    int nodeNum;
    for (nodeNum = 0; nodeNum < NumModels; nodeNum++) {
        if (NodeInst[nodeNum] == intInfo.Inst) {
            break;
        }
    }
    if (nodeNum < NumModels) {
        tMultiNode* node = &Nodes[nodeNum];
        float pitch, yaw;
        yaw = pitch = 0.0f;
        if (EA::Math::fAbs(node->Dir.Vector.X) > 0.00001f) {
            yaw = -node->X2 / (node->X2 + node->Y2);
            yaw *= node->DDir.Vector.Y / node->Dir.Vector.X - node->Dir.Vector.Y * node->DDir.Vector.X / node->X2;
            pitch = 1.0f / EA::Math::fSqrt(node->X2 + node->Y2)
                    * (node->DDir.Vector.Z - node->Dir.Vector.Z * (node->DDir.Vector.X + node->DDir.Vector.Y) / (node->X2 + node->Y2));
        }
        t4Vector velocity = !node->Dir * Velocity;
        t4Vector angVel;
        angVel.Vector.X = 0.0f;
        angVel.Vector.Z = yaw * Velocity;
        angVel.Vector.Y = pitch * Velocity;
        angVel.Vector.W = 0.0f;
        angVel = NodeInst[nodeNum]->m_fmTransform * angVel;
        t4Vector offset = intInfo.Ipos - node->Pos;
        intInfo.Ivel += velocity + offset % angVel;
        intInfo.Iangvel += angVel;
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", render__20cMultiSplineModifier);
#ifdef SKIP_ASM
// Draws every copy but the first (the instance itself) that the view can see.
void cMultiSplineModifier::render()
{
    if (RootTransformDirty) {
        updateRootTransform();
    }
    cInstanceNode* node = Instance->m_pActiveNode;
    cGraphicsMan* graphics = GrMan;
    for (int i = 1; i < NumModels; i++) {
        int clip = graphics->ClipBoundBox(Nodes[i].BoundBox.MinPoint, Nodes[i].BoundBox.MaxPoint,
                                          graphics->GetNetMatrix());
        if (clip != 1) {
            node->makeAnimMats(&NodeInst[i]->m_fmTransform, AnimMats);
            if (clip) {
                node->renderModel(AnimMats, 0x420);
            } else {
                node->renderModel(AnimMats, 0x400);
            }
        }
    }
    if (DrawPath) {
        Spline.draw(Colour);
    }
}
#endif

INCLUDE_ASM("object/splinemodifier", writeToReplayFrame__20cMultiSplineModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves NumModels to FocusCount, the spline, the instance and each copy's instance ID.
void cMultiSplineModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(&NumModels), 0x34);
    Spline.writeToReplayFrame(data);
    data->writeReplayInstance(Instance);
    for (int i = 0; i < NumModels; i++) {
        data->write(reinterpret_cast<const char*>(&NodeInst[i]->m_RID), sizeof(tResourceID));
    }
}
#endif

INCLUDE_RODATA("object/splinemodifier", D_0048EA30);

INCLUDE_RODATA("object/splinemodifier", D_0048EA40);

INCLUDE_RODATA("object/splinemodifier", D_0048EA50);

