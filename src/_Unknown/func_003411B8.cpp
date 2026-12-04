#include "common.h"
#include "intersect/nash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/bxnash.h"
#include "object/flexrailnode.h"
#include "object/railmodifier.h"
#include "object/spline3d.h"

INCLUDE_ASM("_Unknown/func_003411B8", descend__H1Z14SplineCallback_CQ24nash4CellRCX01_v);
#ifdef SKIP_ASM
// Inlined into descend.
inline void SplineCallback::operator()(const nash::Cell& cell) const
{
    for (nash::Node* node = cell.nodesinside[2].head; node; node = node->next) { // 2: typed space nodes
        cTypedSpaceNode* typed = static_cast<cTypedSpaceNode*>(node);
        if (typed->type == kSNT_Rail) {
            // Retail passes the box's minimum twice (as cOverlapList::splineIntersect does).
            static_cast<cRailSpaceNode*>(typed)->Rail->splineIntersect(box.MinPoint, box.MinPoint, intersectpos,
                                                                       splinefiltermask, hit, intersectdist,
                                                                       intersectinfo);
        } else if (typed->type == kSNT_FlexRail) {
            static_cast<cFlexRailSpaceNode*>(typed)->FlexNode->splineIntersect(box.MinPoint, box.MinPoint,
                                                                               intersectpos, splinefiltermask, hit,
                                                                               intersectdist, intersectinfo);
        } else if (typed->type == kSNT_SplineSegment) {
            // The world data's segment records are their own octree nodes.
            tSplineSegmentRecord* segment = reinterpret_cast<tSplineSegmentRecord*>(typed);
            if (segment->m_Parent->m_iFlags & splinefiltermask) {
                intersect::staticSplineSegmentIntersect(segment, box, intersectpos, hit, intersectdist,
                                                        intersectinfo);
            }
        }
    }
}

template void nash::Cell::descend(const SplineCallback& callback) const;
#endif
