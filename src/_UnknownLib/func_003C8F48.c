#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8F48", func_003C8F48);
#ifdef SKIP_ASM
typedef struct tUnknownNode {
    char Unknown00[8];
    struct tUnknownNode* Unknown08; // next
    struct tUnknownNode* Unknown0C;
    struct tUnknownNode* Unknown10; // previous
    char Unknown14[4];
    unsigned short Unknown18;       // the priority
} tUnknownNode;

// Inserts a node into the list headed at *head, after the nodes of lower priority (name unknown).
void func_003C8F48(tUnknownNode** head, tUnknownNode* node)
{
    tUnknownNode* previous = 0;
    tUnknownNode* next = *head;
    if (next && next->Unknown18 < node->Unknown18) {
        previous = next;
        while ((next = previous->Unknown08) != 0 && next->Unknown18 < node->Unknown18) {
            previous = next;
        }
    }
    node->Unknown08 = next;
    if (next) {
        next->Unknown10 = node;
    }
    if (previous == 0) {
        *head = node;
    } else {
        previous->Unknown08 = node;
        node->Unknown10 = previous;
    }
}
#endif
