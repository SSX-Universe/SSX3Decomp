// Out-of-line copies of the inlines in flexrailnode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/flexbridgenode_361558.
#include "common.h"
#include "object/flexrailnode.h"

INCLUDE_ASM("inline/flexrailnode_361578", updateNodes__13cFlexRailNode);
#ifdef SKIP_ASM
void cFlexRailNode::updateNodes() {}
#endif

INCLUDE_ASM("inline/flexrailnode_361578", updateMats__13cFlexRailNode);
#ifdef SKIP_ASM
void cFlexRailNode::updateMats() {}
#endif

INCLUDE_ASM("inline/flexrailnode_361578", applyForce__13cFlexRailNodeRC14tIntersectInfoRC8t4Vector);
#ifdef SKIP_ASM
void cFlexRailNode::applyForce(const tIntersectInfo& info, const t4Vector& force) {}
#endif

INCLUDE_ASM("inline/flexrailnode_361578", updateIntersectInfo__13cFlexRailNodeR14tIntersectInfo);
#ifdef SKIP_ASM
void cFlexRailNode::updateIntersectInfo(tIntersectInfo& info) {}
#endif

INCLUDE_ASM("inline/flexrailnode_361578", getMesh__13cFlexRailNodei);
#ifdef SKIP_ASM
// A flex rail node has no mesh of its own.
int cFlexRailNode::getMesh(int index)
{
    return 0;
}
#endif

INCLUDE_ASM("inline/flexrailnode_361578", isFlexRail__C13cFlexRailNode);
#ifdef SKIP_ASM
bool cFlexRailNode::isFlexRail() const
{
    return true;
}
#endif
