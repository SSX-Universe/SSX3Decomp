#include "common.h"
#include "bx/memman.h"
#include "object/floatingnode.h"
#include "intersect/intersectinfo.h"

INCLUDE_ASM("object/floatingnode", __13cFloatingNodeiP15tInstanceRecordP17tMakeFloatingData);

INCLUDE_ASM("object/floatingnode", __13cFloatingNodeiP14cBxReplayFrame);

INCLUDE_ASM("object/floatingnode", _$_13cFloatingNode);

INCLUDE_ASM("object/floatingnode", initInfo__13cFloatingNode);
#ifdef SKIP_ASM
void cFloatingNode::initInfo()
{
    Info = new ("FloatingBoundBox", 0x20000000, 0) tFloatBoundBoxInfo;
    getBoundBoxInfo(Info->BoundBox, Info->Radius);
}
#endif

INCLUDE_RODATA("object/floatingnode", D_0048E890);

INCLUDE_ASM("object/floatingnode", func_0034EF08);

INCLUDE_ASM("object/floatingnode", updateOverlapSystem__13cFloatingNode);

INCLUDE_ASM("object/floatingnode", restoreOverlapSystem__13cFloatingNode);

INCLUDE_ASM("object/floatingnode", func_0034F120);

INCLUDE_ASM("object/floatingnode", applyForce__13cFloatingNodeRC14tIntersectInfoRC8t4Vector);
#ifdef SKIP_ASM
void cFloatingNode::applyForce(const tIntersectInfo& info, const t4Vector& force)
{
    const t4Matrix* root = getRootTransform();
    t4Vector arm = info.Ipos - root->getOffset();
    t4Vector xAxis = *root * t4Vector::XAxis;
    t4Vector yAxis = *root * t4Vector::YAxis;
    Force += force * info.Inorm;
    t4Vector torque = force % arm;
    TX += torque * xAxis;
    TY += torque * yAxis;
}
#endif

INCLUDE_ASM("object/floatingnode", updateIntersectInfo__13cFloatingNodeR14tIntersectInfo);
#ifdef SKIP_ASM
void cFloatingNode::updateIntersectInfo(tIntersectInfo& info)
{
    cMoveNode::updateIntersectInfo(info);
    const t4Matrix* root = getRootTransform();
    t4Vector arm = info.Ipos - root->getOffset();
    t4Vector xAxis = *root * t4Vector::XAxis;
    t4Vector yAxis = *root * t4Vector::YAxis;
    t4Vector angVel = xAxis * WX + yAxis * WY;
    t4Vector velocity = t4Vector(0.0f, 0.0f, Vel, 0.0f) + arm % angVel;
    info.Ivel += velocity;
    info.Iangvel += angVel;
}
#endif

