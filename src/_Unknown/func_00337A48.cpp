#include "common.h"
#include "intersect/bxnash.h"
#include "intersect/nashcallbacks.h"
#include "intersect/nashquery.h"
#include "intersect/intersectinfo.h"

INCLUDE_ASM("_Unknown/func_00337A48", splineIntersect__7cBXNashRC8t4VectorP14tIntersectInfoUif);
#ifdef SKIP_ASM
// The nearest rail, flex rail or spline segment hit within radius of point over the whole octree (the
// cOverlapList::splineIntersect test run as a nash query; DevvyDont cBXNash_splineIntersect). Nothing in retail
// calls it.
int cBXNash::splineIntersect(const t4Vector& point, tIntersectInfo* info, unsigned int flags, float radius)
{
    bool hit;
    float dist;
    tBoundBox box(point);
    box.expand(radius);
    SplineCallback callback(point, info, flags, hit, dist, box);
    dist = 0.0f;
    hit = false;
    intersect(callback, box);
    return hit;
}
#endif
