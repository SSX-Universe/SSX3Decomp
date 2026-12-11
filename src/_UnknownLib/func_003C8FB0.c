#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8FB0", SFILTER_remove);
#ifdef SKIP_ASM
typedef struct tUnknown003C8FB0 {
    char Unknown00[8];
    struct tUnknown003C8FB0* Unknown08; // next
    char Unknown0C[4];
    struct tUnknown003C8FB0* Unknown10; // previous
} tUnknown003C8FB0;

// Unlinks a node from the list.
void SFILTER_remove(tUnknown003C8FB0** head, tUnknown003C8FB0* node)
{
    tUnknown003C8FB0* previous = *head;
    if (node == previous) {
        *head = previous->Unknown08;
        return;
    }
    while (previous->Unknown08 && previous->Unknown08 != node) {
        previous = previous->Unknown08;
    }
    if (previous->Unknown08 && previous->Unknown08 == node) {
        if (node->Unknown08) {
            node->Unknown08->Unknown10 = previous;
        }
        previous->Unknown08 = previous->Unknown08->Unknown08;
    }
}
#endif
