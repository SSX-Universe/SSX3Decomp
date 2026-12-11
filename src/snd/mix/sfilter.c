#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("snd/mix/sfilter", SFILTER_add);
#ifdef SKIP_ASM
// Inserts a node into the list headed at *head, after the nodes of lower priority (name unknown).
void SFILTER_add(SFILTERNODE** head, SFILTERNODE* node)
{
    SFILTERNODE* previous = 0;
    SFILTERNODE* next = *head;
    if (next && next->priority < node->priority) {
        previous = next;
        while ((next = previous->pfnnext) != 0 && next->priority < node->priority) {
            previous = next;
        }
    }
    node->pfnnext = next;
    if (next) {
        next->pfnprev1 = node;
    }
    if (previous == 0) {
        *head = node;
    } else {
        previous->pfnnext = node;
        node->pfnprev1 = previous;
    }
}
#endif

INCLUDE_ASM("snd/mix/sfilter", SFILTER_remove);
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
