#include "common.h"
#include "main/game.h"
#include "intersect/nash.h"

INCLUDE_ASM("_Unknown/func_0022A408", AddAllPatchesCrossing__18FrustumIntersectorP9CellClipTi);
#ifdef SKIP_ASM
// Tests every patch in the crossing cells, then flushes the last one (crossingpatch with no patch).
void FrustumIntersector::AddAllPatchesCrossing(CellClipT* cells, int count)
{
    for (; count > 0; count--, cells++) {
        for (nash::Node* node = cells->pCell->nodesinside[1].head; node; node = node->next) {
            crossingpatch(reinterpret_cast<tPatchRecord*>(node), cells->uVisMask);
        }
    }
    if (lastpatch) {
        crossingpatch(0, 0);
    }
}
#endif
