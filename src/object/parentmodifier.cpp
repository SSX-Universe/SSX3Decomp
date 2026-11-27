#include "common.h"
#include "object/parentmodifier.h"

INCLUDE_ASM("object/parentmodifier", __15cParentModifierP15tInstanceRecordiRC8t4Vector);
#ifdef SKIP_ASM
cParentModifier::cParentModifier(tInstanceRecord* parent, int mesh, const t4Vector& offset)
    : cPositionModifier(offset)
{
    ParentInst = parent;
    Mesh = mesh;
}
#endif

INCLUDE_ASM("object/parentmodifier", func_00357090);

