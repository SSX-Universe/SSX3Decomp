#include "common.h"
#include "path/basepath.h"
#include "path/pathsys.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0026A638", intersectPath__C5cPathRC8t4VectorR8t4VectorRfR18tPathIntersectInfob);

#ifdef SKIP_ASM
// As the other intersectPath, but resumes from info (the last result) when it holds a node, and stores the
// segment the nearest point is on back into it. A resumed search stops at the first segment whose nearest point
// is inside it, or once it is more than 3000 units past where it started.
float cPath::intersectPath(const t4Vector& pos, t4Vector& point, float& dist, tPathIntersectInfo& info,
                           bool xyOnly) const
{
    float bestDistSq = 1e37f;
    float param = 0.0f;
    float distSq = 0.0f;
    bool resume = info.NodeID >= 0;
    t4Vector cur;
    float total;
    float limit;
    int i;
    if (resume) {
        total = info.Param;
        i = info.NodeID;
        cur = info.Pos;
        limit = total + 3000.0f;
    } else {
        i = 0;
        total = 0.0f;
        limit = 1e37f;
        cur = t4Vector(Start, 1.0f);
    }
    for (; i < NumNodes; i++) {
        t4Vector dir(Nodes[i].Dir, 0.0f);
        float len = Nodes[i].Len;
        t4Vector diff = pos - cur;
        float along;
        if (xyOnly) {
            along = diff.x * dir.x + diff.y * dir.y;
        } else {
            along = diff * dir;
        }
        float t = bracket(0.0f, along, len);
        t4Vector nearest = cur + dir * t;
        diff = pos - nearest;
        float sq;
        if (xyOnly) {
            sq = diff.x * diff.x + diff.y * diff.y;
        } else {
            sq = diff * diff;
        }
        if (sq < bestDistSq) {
            bestDistSq = sq;
            if (xyOnly) {
                distSq = sq;
            } else {
                distSq = diff.x * diff.x + diff.y * diff.y;
            }
            param = total + t;
            point = nearest;
            info.Pos = cur;
            info.Param = total;
            info.NodeID = i;
            if (resume && t == along) {
                break;
            }
        }
        if (total > limit) {
            break;
        }
        cur += dir * len;
        total += len;
    }
    dist = EA::Math::fSqrt(distSq);
    return param;
}
#endif
