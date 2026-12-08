#include "common.h"
#include "object/flexrailnode.h"

INCLUDE_ASM("_Unknown/cFlexRailNode", updateNodes__13cFlexRailNode);
#ifdef SKIP_ASM
void cFlexRailNode::updateNodes() {}
#endif

INCLUDE_ASM("_Unknown/cFlexRailNode", updateMats__13cFlexRailNode);
#ifdef SKIP_ASM
void cFlexRailNode::updateMats() {}
#endif

INCLUDE_ASM("_Unknown/cFlexRailNode", applyForce__13cFlexRailNodeRC14tIntersectInfoRC8t4Vector);
#ifdef SKIP_ASM
void cFlexRailNode::applyForce(const tIntersectInfo& info, const t4Vector& force) {}
#endif

INCLUDE_ASM("_Unknown/cFlexRailNode", updateIntersectInfo__13cFlexRailNodeR14tIntersectInfo);
#ifdef SKIP_ASM
void cFlexRailNode::updateIntersectInfo(tIntersectInfo& info) {}
#endif

INCLUDE_ASM("_Unknown/cFlexRailNode", getMesh__13cFlexRailNodei);
#ifdef SKIP_ASM
// A flex rail node has no mesh of its own.
int cFlexRailNode::getMesh(int index)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/cFlexRailNode", isFlexRail__C13cFlexRailNode);
#ifdef SKIP_ASM
bool cFlexRailNode::isFlexRail() const
{
    return true;
}
#endif
