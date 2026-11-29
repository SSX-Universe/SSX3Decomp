#include "common.h"
#include "object/flexrailnode.h"
#include "util/objectinterface.h"
#include "intersect/bxnash.h"
#include "bx/memman.h"

INCLUDE_ASM("object/flexrailnode", func_00347D90);

INCLUDE_ASM("object/flexrailnode", func_00347EA8);

INCLUDE_ASM("object/flexrailnode", func_00347F90);

INCLUDE_ASM("object/flexrailnode", update__13cFlexRailNode);
#ifdef SKIP_ASM
void cFlexRailNode::update()
{
    updateNodes();
    updateMats();
    updateSpaceHash();
}
#endif

INCLUDE_ASM("object/flexrailnode", updateSpaceHash__13cFlexRailNode);
#ifdef SKIP_ASM
// Recomputes the bounds and moves the rail's node in the collision octree to match.
void cFlexRailNode::updateSpaceHash()
{
    tBoundBox oldBox = BoundBox;
    const tBoundBox& box = BoundBox;
    updateBoundBox();
    cObjectInterface::getNash()->movenode(nash::kNodeType2, Node, box, oldBox);
}
#endif

INCLUDE_ASM("object/flexrailnode", render__13cFlexRailNode);

INCLUDE_ASM("object/flexrailnode", splineIntersect__13cFlexRailNodeRC8t4VectorN21UiRbRfP14tIntersectInfo);

INCLUDE_ASM("object/flexrailnode", writeToReplayFrame__13cFlexRailNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlexRailNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
    cFlexRailNodeState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cFlexRailNodeState));
}
#endif

INCLUDE_ASM("object/flexrailnode", addSpaceHash__13cFlexRailNode);
#ifdef SKIP_ASM
// 97%: retail orders the three stores differently (see docs/problematic_functions.md).
void cFlexRailNode::addSpaceHash()
{
    Node = new ("FlexRailSpaceNode", 0x20000000, 0) cFlexRailSpaceNode(this);
    cObjectInterface::getNash()->addnode(nash::kNodeType2, Node, BoundBox);
}
#endif

INCLUDE_ASM("object/flexrailnode", remSpaceHash__13cFlexRailNode);
#ifdef SKIP_ASM
void cFlexRailNode::remSpaceHash()
{
    cObjectInterface::getNash()->remnode(nash::kNodeType2, Node, BoundBox);
    delete Node;
    Node = 0;
}
#endif

INCLUDE_ASM("object/flexrailnode", func_00348D98);

INCLUDE_ASM("object/flexrailnode", func_00348FA0);

INCLUDE_ASM("object/flexrailnode", func_003490B0);

INCLUDE_ASM("object/flexrailnode", func_00349110);

INCLUDE_ASM("object/flexrailnode", func_00349220);

INCLUDE_ASM("object/flexrailnode", func_003492A8);

INCLUDE_ASM("object/flexrailnode", func_00349798);

INCLUDE_ASM("object/flexrailnode", func_00349840);

INCLUDE_ASM("object/flexrailnode", updateNodes__14cFloatRailNode);

INCLUDE_ASM("object/flexrailnode", func_00349AD0);

INCLUDE_ASM("object/flexrailnode", func_00349B48);

INCLUDE_ASM("object/flexrailnode", func_00349DB0);

INCLUDE_ASM("object/flexrailnode", func_00349EB8);

INCLUDE_ASM("object/flexrailnode", func_00349F18);

INCLUDE_ASM("object/flexrailnode", func_0034A028);

INCLUDE_ASM("object/flexrailnode", func_0034A0B0);

INCLUDE_RODATA("object/flexrailnode", D_0048E7C8);

INCLUDE_RODATA("object/flexrailnode", D_0048E7D8);

INCLUDE_RODATA("object/flexrailnode", D_0048E7F0);

INCLUDE_RODATA("object/flexrailnode", D_0048E808);

INCLUDE_RODATA("object/flexrailnode", D_0048E820);

INCLUDE_RODATA("object/flexrailnode", D_0048E830);

