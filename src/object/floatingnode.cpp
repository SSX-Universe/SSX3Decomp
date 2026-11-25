#include "common.h"
#include "bx/memman.h"
#include "object/floatingnode.h"

INCLUDE_ASM("object/floatingnode", initInfo__13cFloatingNode);
#ifdef SKIP_ASM
void cFloatingNode::initInfo()
{
    Info = new ("FloatingBoundBox", 0x20000000, 0) tFloatBoundBoxInfo;
    getBoundBoxInfo(Info->BoundBox, Info->Radius);
}
#endif

INCLUDE_RODATA("object/floatingnode", D_0048E890);

