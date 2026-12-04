#include "common.h"
#include "path/basepath.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0026A428", intersectPath__C5cPathRC8t4VectorR8t4VectorRfb);

#ifdef SKIP_ASM
// The distance along the path of the point on it nearest pos. point gets that point and dist its distance from pos
// in x and y. With xyOnly set the search measures in x and y only.
float cPath::intersectPath(const t4Vector& pos, t4Vector& point, float& dist, bool xyOnly) const
{
    t4Vector cur(Start, 1.0f);
    float bestDistSq = 1e37f;
    float param = 0.0f;
    float distSq = 0.0f;
    float total = 0.0f;
    for (int i = 0; i < NumNodes; i++) {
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
        }
        cur += dir * len;
        total += len;
    }
    dist = EA::Math::fSqrt(distSq);
    return param;
}
#endif
