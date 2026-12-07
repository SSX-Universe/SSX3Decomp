#include "common.h"
#include "intersect/riderspheretree.h"

INCLUDE_ASM("_Unknown/func_00329CE0", func_00329CE0__C16cRiderSphereTreeR9tBoundBox);
#ifdef SKIP_ASM
void cRiderSphereTree::func_00329CE0(tBoundBox& box) const
{
    box.MinPoint = box.MaxPoint = boundCen;
    for (int i = 0; i < listLen; i++) {
        const tSphereList* s = &sphList[i];
        float r = s->rad;
        float v;
        if ((v = s->cen.x - r) < box.MinPoint.x) {
            box.MinPoint.x = v;
        }
        if ((v = s->cen.y - r) < box.MinPoint.y) {
            box.MinPoint.y = v;
        }
        if ((v = s->cen.z - r) < box.MinPoint.z) {
            box.MinPoint.z = v;
        }
        if (box.MaxPoint.x < (v = s->cen.x + r)) {
            box.MaxPoint.x = v;
        }
        if (box.MaxPoint.y < (v = s->cen.y + r)) {
            box.MaxPoint.y = v;
        }
        if (box.MaxPoint.z < (v = s->cen.z + r)) {
            box.MaxPoint.z = v;
        }
    }
}
#endif
