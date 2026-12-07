#include "common.h"
#include "intersect/worldrider.h"
#include "intersect/intersectinfo.h"
#include "intersect/tree.h"

INCLUDE_ASM("_Unknown/func_0032FA30", IsSphTreeInt__C11cWorldRiderP12bxSphereTreeP14tIntersectInfoi);
#ifdef SKIP_ASM
int cWorldRider::IsSphTreeInt(bxSphereTree* tree, tIntersectInfo* ti, int num) const
{
    if (tree->IsRiderTreeCollision(st, ti->Inorm, ti->Ipos)) {
        ti->Iparam = ~ti->Inorm;
        ti->Inorm /= ti->Iparam;
        return 1;
    }
    return 0;
}
#endif
