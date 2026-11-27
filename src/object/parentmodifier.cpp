#include "common.h"
#include "object/parentmodifier.h"

INCLUDE_ASM("object/parentmodifier", func_00357000);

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

INCLUDE_ASM("object/parentmodifier", func_00357108);

INCLUDE_ASM("object/parentmodifier", func_00357210);

INCLUDE_ASM("object/parentmodifier", func_00357278);

INCLUDE_ASM("object/parentmodifier", __15cMagnetModifierP15tInstanceRecordRC8t4Matrixff);

