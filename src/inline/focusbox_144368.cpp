// The out-of-line copy of FocusCallback::operator() (ai/focusbox.h; July 17 has it as a linkonce section), in the ai
// unity unit's inline run after inline/dangerman_1441A0.
#include "common.h"
#include "ai/focusbox.h"
#include "intersect/nash.h"

INCLUDE_ASM("inline/focusbox_144368", __cl__C13FocusCallbackRCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
// Adds the cell to the query if it is near any of the boxes: within 0.2 of a cell size of the box on every axis
// (the PSP asks key.iscrossingbox here). Cells below level 14 take their whole subtree, the others descend.
// The do/while on a near flag keeps retail's test-at-the-top shape (a for or while loop gets rotated: 86-94%).
void FocusCallback::operator()(const nash::Cell& cell, const nash::CellKey& key) const
{
    int n = numboxes;
    int i = 0;
    bool near;
    do {
        if (i == n) {
            return;
        }
        float size = ipow2f(key.level);
        // The box's address as an integer sum, so the offset comes first (retail's addu order; a pointer add is
        // reordered).
        const tBoundBox& box = *reinterpret_cast<const tBoundBox*>(i * sizeof(tBoundBox) + reinterpret_cast<unsigned int>(boxes));
        near = false;
        if ((key.x - 0.2f) * size <= box.MaxPoint.Vector.X && (key.y - 0.2f) * size <= box.MaxPoint.Vector.Y
            && (key.z - 0.2f) * size <= box.MaxPoint.Vector.Z && box.MinPoint.Vector.X <= (key.x + 1 + 0.2f) * size
            && box.MinPoint.Vector.Y <= (key.y + 1 + 0.2f) * size && box.MinPoint.Vector.Z <= (key.z + 1 + 0.2f) * size) {
            near = true;
        }
        i++;
    } while (!near);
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
