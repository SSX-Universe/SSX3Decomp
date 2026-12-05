#include "common.h"
#include "intersect/nash.h"

INCLUDE_ASM("_Unknown/findkey", findkey__Q24nash4NashRQ24nash7CellKeyRC9tBoundBox);
#ifdef SKIP_ASM
// Starts at the cell around the box's centre whose level matches the box's largest side (at least level 11), then
// moves up a level until the cell holds the box.
void nash::Nash::findkey(CellKey& key, const tBoundBox& box)
{
    t4Vector size = box.MaxPoint - box.MinPoint;
    t4Vector centre = box.MinPoint + 0.5f * size;
    float m = size.x;
    if (m < size.y) {
        m = size.y;
    }
    if (m < size.z) {
        m = size.z;
    }
    float scaled = m * 0.71428573f;
    key.level = ((*(int*)&scaled >> 23) & 0xFF) - 127;
    if (key.level < 11) {
        key.level = 11;
    }
    float cell = ipow2f(key.level);
    // Each coordinate rounds down (the PSP build calls EA::Math::fFloor).
    float f = centre.x / cell;
    float t = (float)(int)f;
    int n = (int)f;
    if (f < t) {
        n--;
    }
    key.x = n;
    f = centre.y / cell;
    t = (float)(int)f;
    n = (int)f;
    if (f < t) {
        n--;
    }
    key.y = n;
    f = centre.z / cell;
    t = (float)(int)f;
    n = (int)f;
    if (f < t) {
        n--;
    }
    key.z = n;
    while (!key.isboxinside(box)) {
        key = key.parent();
    }
}
#endif
