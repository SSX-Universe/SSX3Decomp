#include "common.h"
#include "intersect/worldinttypes.h"
#include "object/parentmodifier.h"
#include "object/avasplinemodifier.h"
#include "replay/frameptr.h"
#include "object/magnetmodifier.h"
#include "object/instancenode.h"
#include "intersect/intersectinfo.h"
#include "ai/being.h"
#include "util/objectinterface.h"

INCLUDE_ASM("object/parentmodifier", updateRootTransform__17cPositionModifier);
#ifdef SKIP_ASM
// The transform's translation follows Offset.
void cPositionModifier::updateRootTransform()
{
    Transform.setOffset(Offset);
    RootTransformDirty = false;
}
#endif

INCLUDE_ASM("object/parentmodifier", writeToReplayFrame__17cPositionModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPositionModifier::writeToReplayFrame(cBxReplayFrame* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cPositionModifierState*>(this)),
                 sizeof(cPositionModifierState));
}
#endif

INCLUDE_ASM("object/parentmodifier", __15cParentModifierP15tInstanceRecordiRC8t4Vector);
#ifdef SKIP_ASM
cParentModifier::cParentModifier(tInstanceRecord* parent, int mesh, const t4Vector& offset)
    : cPositionModifier(offset)
{
    ParentInst = parent;
    Mesh = mesh;
}
#endif

INCLUDE_ASM("object/parentmodifier", __15cParentModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
cParentModifier::cParentModifier(cBxReplayFrame* data)
    : cPositionModifier(data)
{
    data->read(reinterpret_cast<char*>(&Mesh), 4);
    ParentInst = data->readReplayInstance();
}
#endif

INCLUDE_ASM("object/parentmodifier", updateRootTransform__15cParentModifier);
#ifdef SKIP_ASM
// Moves the object with the parent's mesh: the mesh's matrix, with the offset applied in its space.
void cParentModifier::updateRootTransform()
{
    cInstanceNode* node = ParentInst->m_pActiveNode;
    if (node != 0) {
        if (node->hasAnimMats()) {
            Transform = *node->getAnimMat(Mesh);
        } else {
            cInstanceNode::buildMeshMat(ParentInst, Mesh, Transform);
        }
        // Reading the translation row through t4Matrix::getOffset loads it from a different base register.
        t4Vector position = t4Vector(reinterpret_cast<t4Vector&>(Transform.Unknown00[3])) + Transform * Offset;
        reinterpret_cast<t4Vector&>(Transform.Unknown00[3]) = position;
    }
    RootTransformDirty = false;
}
#endif

INCLUDE_ASM("object/parentmodifier", updateIntersectInfo__15cParentModifierR14tIntersectInfo);
#ifdef SKIP_ASM
// Lets the parent's node fill in the hit, as a hit on the parent's mesh.
void cParentModifier::updateIntersectInfo(tIntersectInfo& info)
{
    if (ParentInst != 0) {
        cInstanceNode* node = ParentInst->m_pActiveNode;
        if (node != 0) {
            int mesh = info.Mesh;
            info.Mesh = Mesh;
            node->updateIntersectInfo(info);
            info.Mesh = mesh;
        }
    }
}
#endif

INCLUDE_ASM("object/parentmodifier", writeToReplayFrame__15cParentModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cParentModifier::writeToReplayFrame(cBxReplayFrame* frame)
{
    cPositionModifier::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&Mesh), sizeof(Mesh));
    frame->writeReplayInstance(ParentInst);
}
#endif

INCLUDE_ASM("object/parentmodifier", __15cMagnetModifierP15tInstanceRecordRC8t4Matrixff);
#ifdef SKIP_ASM
cMagnetModifier::cMagnetModifier(tInstanceRecord* instance, const t4Matrix& transform, float radius,
                                 float strength)
{
    Instance = instance;
    Radius = radius;
    Speed = strength * (100.0f / 3.6f); // km/h to cm/s
    Being = -1;
    Time = 0.0f;
    AllowCollide = false;
    Transform = transform;
    // The translation row; getOffset() itself loads through a different base register here.
    t4Vector offset = reinterpret_cast<const t4Vector&>(Transform.Unknown00[3]);
    Offset = offset;
    RootTransformDirty = true;
}
#endif

INCLUDE_ASM("object/parentmodifier", __15cMagnetModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
cMagnetModifier::cMagnetModifier(cBxReplayFrame* data)
{
    Instance = data->readReplayInstance();
    data->read(reinterpret_cast<char*>(static_cast<cMagnetModifierState*>(this)), sizeof(cMagnetModifierState));
    data->read(reinterpret_cast<char*>(&Transform), sizeof(Transform));
    RootTransformDirty = true;
}
#endif

INCLUDE_ASM("object/parentmodifier", update__15cMagnetModifier);
#ifdef SKIP_ASM
// Moves towards the rider that took the magnet, faster the longer it has been moving. Close enough (or when
// the step would overshoot), it lets the rider collide with it.
void cMagnetModifier::update()
{
    if (Being >= 0) {
        Time += cObjectInterface::getUpdateTime();
        t4Vector delta = cObjectInterface::getPosition(Being) - Offset;
        float distance = ~delta;
        if (distance < 50.0f) {
            AllowCollide = true;
        } else {
            t4Vector step = delta * (Speed / distance * Time);
            if (~step > distance) {
                AllowCollide = true;
                step = delta;
            }
            Offset += step;
        }
        RootTransformDirty = true;
    }
}
#endif

INCLUDE_ASM("object/parentmodifier", updateRootTransform__15cMagnetModifier);
#ifdef SKIP_ASM
void cMagnetModifier::updateRootTransform()
{
    Transform.setOffset(Offset);
    RootTransformDirty = false;
}
#endif

INCLUDE_ASM("object/parentmodifier", intersect__15cMagnetModifierR19cWorldIntersectTypeP14tIntersectInfoii);
#ifdef SKIP_ASM
// Hits against the magnet's bounding box, reported as hits on its instance.
int cMagnetModifier::intersect(cWorldIntersectType& type, tIntersectInfo* info, int mesh, int flags)
{
    int count = 0;
    if (flags & 1) {
        t3Vector min;
        t3Vector max;
        count = type.IsBoxInt(min = BoundBox.MinPoint, max = BoundBox.MaxPoint, info, mesh);
        for (int i = 0; i < count; i++) {
            info[i].Init();
            info[i].HitType = 1;
            info[i].Inst = Instance;
            info[i].Mesh = 0;
            info[i].SphTree = 0;
            info[i].Ivel = t4Vector::Zero;
            info[i].Iangvel = t4Vector::Zero;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("object/parentmodifier", runCollide__15cMagnetModifieri);
#ifdef SKIP_ASM
// The first human to collide takes the magnet; only that being collides with it afterwards.
bool cMagnetModifier::runCollide(int index)
{
    if (Being < 0) {
        if (cObjectInterface::getBeing(index)->isHuman()) {
            Being = index;
        }
    } else if (Being == index) {
        return AllowCollide;
    }
    return false;
}
#endif

INCLUDE_ASM("object/parentmodifier", writeToReplayFrame__15cMagnetModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMagnetModifier::writeToReplayFrame(cBxReplayFrame* frame)
{
    frame->writeReplayInstance(Instance);
    frame->write(reinterpret_cast<const char*>(static_cast<cMagnetModifierState*>(this)),
                 sizeof(cMagnetModifierState));
    frame->write(reinterpret_cast<const char*>(&Transform), sizeof(Transform));
}
#endif

INCLUDE_ASM("object/parentmodifier", __18cAvaSplineModifierP15tInstanceRecord);
#ifdef SKIP_ASM
cAvaSplineModifier::cAvaSplineModifier(tInstanceRecord* instance)
{
    Instance = instance;
    Radius = 0.0f;
    Transform = instance->m_fmTransform;
}
#endif

INCLUDE_ASM("object/parentmodifier", __18cAvaSplineModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
cAvaSplineModifier::cAvaSplineModifier(cBxReplayFrame* frame)
{
    Instance = frame->readReplayInstance();
    // The saved state: BoundBox, Radius and Unknown34 (the PSP's cAvaSplineModifierState).
    frame->read(reinterpret_cast<char*>(&BoundBox), 0x30);
    cObjectInterface::getAvaSplineTransform(Instance, Transform);
}
#endif

INCLUDE_ASM("object/parentmodifier", update__18cAvaSplineModifier);
#ifdef SKIP_ASM
void cAvaSplineModifier::update()
{
    cObjectInterface::getAvaSplineTransform(Instance, Transform);
}
#endif

INCLUDE_ASM("object/parentmodifier", writeToReplayFrame__18cAvaSplineModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAvaSplineModifier::writeToReplayFrame(cBxReplayFrame* frame)
{
    frame->writeReplayInstance(Instance);
    frame->write(reinterpret_cast<const char*>(&BoundBox), 0x30);
}
#endif
