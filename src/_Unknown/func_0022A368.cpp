#include "common.h"
#include "main/game.h"
#include "intersect/nash.h"

INCLUDE_ASM("_Unknown/func_0022A368", AddAllInstancesCrossing__18FrustumIntersectorP9CellClipTi);
#ifdef SKIP_ASM
// Tests every instance in the crossing cells, then flushes the last one (crossinginstance with no instance).
void FrustumIntersector::AddAllInstancesCrossing(CellClipT* cells, int count)
{
    for (; count > 0; count--, cells++) {
        for (nash::Node* node = cells->pCell->nodesinside[0].head; node; node = node->next) {
            crossinginstance(reinterpret_cast<tInstanceRecord*>(node), cells->uVisMask);
        }
    }
    if (lastinstance) {
        crossinginstance(0, 0);
    }
}
#endif
