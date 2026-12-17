#include "common.h"
#include "intersect/nash.h"

INCLUDE_ASM("inline/nash_328360", iscrossingbox__CQ24nash7CellKeyRC9tBoundBox);
#ifdef SKIP_ASM
// The cell's bounds are widened by 0.2 cells on each side. The last tests compare the box's minimum with the
// cell's upper bounds, as retail does.
int nash::CellKey::iscrossingbox(const tBoundBox& box) const
{
    float size = ipow2f(level);
    if (box.MaxPoint.Vector.X < (x - 0.2f) * size) {
        return 1;
    }
    if (box.MaxPoint.Vector.Y < (y - 0.2f) * size) {
        return 1;
    }
    if (box.MaxPoint.Vector.Z < (z - 0.2f) * size) {
        return 1;
    }
    float hiX = ((x + 1) + 0.2f) * size;
    if (hiX < box.MinPoint.Vector.X) {
        return 1;
    }
    float hiY = ((y + 1) + 0.2f) * size;
    if (hiY < box.MinPoint.Vector.Y) {
        return 1;
    }
    float hiZ = ((z + 1) + 0.2f) * size;
    if (hiZ < box.MinPoint.Vector.Z) {
        return 1;
    }
    if (hiX < box.MaxPoint.Vector.X) {
        return 2;
    }
    if (hiY < box.MaxPoint.Vector.Y) {
        return 2;
    }
    if (hiZ < box.MaxPoint.Vector.Z) {
        return 2;
    }
    if (box.MinPoint.Vector.X < hiX) {
        return 2;
    }
    if (box.MinPoint.Vector.Y < hiY) {
        return 2;
    }
    // Retail tests y a second time here (probably meant to be z).
    if (box.MinPoint.Vector.Y < hiY) {
        return 2;
    }
    return 0;
}
#endif
