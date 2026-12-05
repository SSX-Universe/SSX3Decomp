#include "common.h"
#include "ai/focusbox.h"
#include "intersect/nash.h"

INCLUDE_ASM("_Unknown/FocusCallback___cl", __cl__C13FocusCallbackRCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
// Adds the cell to the query if it is near any of the boxes: within 0.2 of a cell size of the box on every axis
// (the PSP asks key.iscrossingbox here). Cells below level 14 take their whole subtree, the others descend.
// The goto loop keeps retail test-at-the-top shape (a for or while loop gets rotated: 86-94%).
void FocusCallback::operator()(const nash::Cell& cell, const nash::CellKey& key) const
{
    int i = 0;
loop:
    if (i == numboxes) {
        return;
    }
    {
        float size = ipow2f(key.level);
        const tBoundBox& box = boxes[i];
        bool near = (key.x - 0.2f) * size <= box.MaxPoint.x && (key.y - 0.2f) * size <= box.MaxPoint.y
                    && (key.z - 0.2f) * size <= box.MaxPoint.z && box.MinPoint.x <= (key.x + 1 + 0.2f) * size
                    && box.MinPoint.y <= (key.y + 1 + 0.2f) * size && box.MinPoint.z <= (key.z + 1 + 0.2f) * size;
        if (!near) {
            i++;
            goto loop;
        }
    }
    {
        bool recurse = key.level < 14;
        query.addcell(&cell, recurse);
        if (recurse) {
            return;
        }
        cell.traverse(*this, key);
    }
}
#endif
