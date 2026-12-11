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

INCLUDE_ASM("snd/mix/sfilter", SFILTER_release);
#ifdef SKIP_ASM
// Runs a node's restore function, if it has one (name unknown).
int SFILTER_release(SFILTERNODE* node)
{
    if (node->restorefn != 0) {
        node->restorefn(node);
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/mix/sfilter", SFILTER_releasegraph);
#ifdef SKIP_ASM
// Calls each node's restore function after those of its two inputs, marking it clean (name unknown).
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

INCLUDE_ASM("snd/mix/sfilter", SFILTER_connect);
#ifdef SKIP_ASM
// Feeds output 1 or 2 of source into input 1 or 2 of target (FIFA 2005 sfilter.o); -1 when that input is taken.
int SFILTER_connect(SFILTERNODE* source, SFILTERNODE* target, int output, int input)
{
    if (output == 1 && input == 1 && !target->pfnnext) {
        source->pfnprev1 = target;
        target->pfnnext = source;
        target->requester = input;
        return 0;
    }
    if (output == 1 && input == 2 && !target->pfnnext2) {
        source->pfnprev1 = target;
        target->pfnnext2 = source;
        target->requester = output;
        return 0;
    }
    if (output == 2 && input == 1 && !target->pfnnext) {
        source->pfnprev2 = target;
        target->pfnnext = source;
        target->requester = output;
        return 0;
    }
    if (output == 2 && input == 2 && !target->pfnnext2) {
        source->pfnprev2 = target;
        target->pfnnext2 = source;
        target->requester = input;
        return 0;
    }
    return -1;
}
#endif

INCLUDE_ASM("snd/mix/sfilter", SFILTER_disconnect);
#ifdef SKIP_ASM
// Undoes SFILTER_connect; -1 when the two aren't connected that way (name unknown).
int SFILTER_disconnect(SFILTERNODE* source, SFILTERNODE* target, int output, int input)
{
    if (output == 1 && input == 1 && source->pfnprev1 == target && target->pfnnext == source) {
        source->pfnprev1 = 0;
        target->pfnnext = 0;
        return 0;
    }
    if (output == 1 && input == 2 && source->pfnprev1 == target && target->pfnnext2 == source) {
        source->pfnprev1 = 0;
        target->pfnnext2 = 0;
        return 0;
    }
    if (output == 2 && input == 1 && source->pfnprev2 == target && target->pfnnext == source) {
        source->pfnprev2 = 0;
        target->pfnnext = 0;
        return 0;
    }
    if (output == 2 && input == 2 && source->pfnprev2 == target && target->pfnnext2 == source) {
        source->pfnprev2 = 0;
        target->pfnnext2 = 0;
        return 0;
    }
    return -1;
}
#endif
