#include "common.h"
#include "bx/memman.h"
#include "object/floatingnode.h"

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

INCLUDE_ASM("object/floatingnode", func_0034F600);

INCLUDE_ASM("object/floatingnode", updateIntersectInfo__13cFloatingNodeR14tIntersectInfo);

