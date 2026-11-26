#include "common.h"
#include "object/railmodifier.h"
#include "util/objectinterface.h"
#include "intersect/bxnash.h"
#include "replay/frameptr.h"

INCLUDE_ASM("object/railmodifier", updateBoundBox__13cRailModifier);

INCLUDE_ASM("object/railmodifier", buildXform__13cRailModifier);

INCLUDE_ASM("object/railmodifier", update__13cRailModifier);
#ifdef SKIP_ASM
// Recomputes the bounds and moves the rail's octree node to match.
void cRailModifier::update()
{
    tBoundBox oldBox = BoundBox;
    const tBoundBox& box = BoundBox;
    updateBoundBox();
    cObjectInterface::getNash()->movenode(nash::kNodeType2, Node, box, oldBox);
}
#endif

INCLUDE_ASM("object/railmodifier", writeToReplayFrame__13cRailModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    const cRailModifierState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRailModifierState));
    data->writeReplayInstance(Instance);
}
#endif

