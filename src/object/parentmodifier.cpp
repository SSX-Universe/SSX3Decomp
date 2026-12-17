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

INCLUDE_ASM("object/parentmodifier", __15cParentModifierP15tInstanceRecordiRC8t4Vector);
#ifdef SKIP_ASM
cParentModifier::cParentModifier(tInstanceRecord* parentinst, int mesh, const t4Vector& offset)
    : cPositionModifier(offset)
{
    ParentInst = parentinst;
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
        t4Vector position = t4Vector(static_cast<t4Vector&>(Transform.Rows.Offset)) + Transform * Offset;
        Transform.Rows.Offset = position;
    }
    RootTransformDirty = false;
}
#endif

INCLUDE_ASM("object/parentmodifier", updateIntersectInfo__15cParentModifierR14tIntersectInfo);
#ifdef SKIP_ASM
// Lets the parent's node fill in the hit, as a hit on the parent's mesh.
void cParentModifier::updateIntersectInfo(tIntersectInfo& intInfo)
{
    if (ParentInst != 0) {
        cInstanceNode* node = ParentInst->m_pActiveNode;
        if (node != 0) {
            int mesh = intInfo.Mesh;
            intInfo.Mesh = Mesh;
            node->updateIntersectInfo(intInfo);
            intInfo.Mesh = mesh;
        }
    }
}
#endif

INCLUDE_ASM("object/parentmodifier", writeToReplayFrame__15cParentModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cParentModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    cPositionModifier::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&Mesh), sizeof(Mesh));
    data->writeReplayInstance(ParentInst);
}
#endif

INCLUDE_ASM("object/parentmodifier", __15cMagnetModifierP15tInstanceRecordRC8t4Matrixff);
#ifdef SKIP_ASM
cMagnetModifier::cMagnetModifier(tInstanceRecord* inst, const t4Matrix& mat, float radius,
                                 float speed)
{
    Instance = inst;
    Radius = radius;
    Speed = speed * (100.0f / 3.6f); // km/h to cm/s
    Being = -1;
    Time = 0.0f;
    AllowCollide = false;
    Transform = mat;
    // The translation row; getOffset() itself loads through a different base register here.
    t4Vector offset = static_cast<const t4Vector&>(Transform.Rows.Offset);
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
// 97.43%: loop registers differ (see docs/problematic_functions.md).
int cMagnetModifier::intersect(cWorldIntersectType& w, tIntersectInfo* intInfo, int num, int flags)
{
    int inum = 0;
    if (flags & 1) {
        inum = w.IsBoxInt(t3Vector(BoundBox.MinPoint), t3Vector(BoundBox.MaxPoint), intInfo, num);
        for (int i = 0; i < inum; i++) {
            tIntersectInfo& hit = intInfo[i];
            hit.Init();
            hit.HitType = kHITTYPE_MODEL;
            hit.Inst = Instance;
            hit.Mesh = 0;
            hit.SphTree = 0;
            hit.Ivel = t4Vector::Zero;
            hit.Iangvel = t4Vector::Zero;
        }
    }
    return inum;
}
#endif

INCLUDE_ASM("object/parentmodifier", runCollide__15cMagnetModifieri);
#ifdef SKIP_ASM
// The first human to collide takes the magnet; only that being collides with it afterwards.
bool cMagnetModifier::runCollide(int being)
{
    if (Being < 0) {
        if (cObjectInterface::getBeing(being)->isHuman()) {
            Being = being;
        }
    } else if (Being == being) {
        return AllowCollide;
    }
    return false;
}
#endif

INCLUDE_ASM("object/parentmodifier", writeToReplayFrame__15cMagnetModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMagnetModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    data->writeReplayInstance(Instance);
    data->write(reinterpret_cast<const char*>(static_cast<cMagnetModifierState*>(this)),
                 sizeof(cMagnetModifierState));
    data->write(reinterpret_cast<const char*>(&Transform), sizeof(Transform));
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
cAvaSplineModifier::cAvaSplineModifier(cBxReplayFrame* data)
{
    Instance = data->readReplayInstance();
    // The saved state: BoundBox, Radius and Unknown34 (the PSP's cAvaSplineModifierState).
    data->read(reinterpret_cast<char*>(&BoundBox), 0x30);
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
void cAvaSplineModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    data->writeReplayInstance(Instance);
    data->write(reinterpret_cast<const char*>(&BoundBox), 0x30);
}
#endif
