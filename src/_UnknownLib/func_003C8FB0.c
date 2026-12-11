#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("_UnknownLib/func_003C8FB0", SFILTER_remove);
#ifdef SKIP_ASM
// Unlinks a node from the list.
void SFILTER_remove(SFILTERNODE** head, SFILTERNODE* node)
{
    SFILTERNODE* previous = *head;
    if (node == previous) {
        *head = previous->pfnnext;
        return;
    }
    while (previous->pfnnext && previous->pfnnext != node) {
        previous = previous->pfnnext;
    }
    if (previous->pfnnext && previous->pfnnext == node) {
        if (node->pfnnext) {
            node->pfnnext->pfnprev1 = previous;
        }
        previous->pfnnext = previous->pfnnext->pfnnext;
    }
}
#endif
