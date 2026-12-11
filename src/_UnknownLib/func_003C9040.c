#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("_UnknownLib/func_003C9040", SFILTER_releasegraph);
#ifdef SKIP_ASM
// Calls each node's function after those of its two children.
void SFILTER_releasegraph(SFILTERNODE* node)
{
    if (node->pfnnext && !node->pfnnext->clean) {
        SFILTER_releasegraph(node->pfnnext);
    }
    if (node->pfnnext2 && !node->pfnnext2->clean) {
        SFILTER_releasegraph(node->pfnnext2);
    }
    if (node->restorefn) {
        node->restorefn(node);
    }
    node->clean = 1;
}
#endif
