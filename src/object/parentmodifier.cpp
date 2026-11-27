#include "common.h"
#include "object/parentmodifier.h"
#include "replay/frameptr.h"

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

INCLUDE_ASM("object/parentmodifier", updateRootTransform__15cParentModifier);

INCLUDE_ASM("object/parentmodifier", updateIntersectInfo__15cParentModifierR14tIntersectInfo);

INCLUDE_ASM("object/parentmodifier", writeToReplayFrame__15cParentModifierP14cBxReplayFrame);

INCLUDE_ASM("object/parentmodifier", __15cMagnetModifierP15tInstanceRecordRC8t4Matrixff);

