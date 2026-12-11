#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C62E8", SNDLINKI_pop);
#ifdef SKIP_ASM
typedef struct tUnknownListNode {
    struct tUnknownListNode* next;
    struct tUnknownListNode* prev;
} tUnknownListNode;

typedef struct {
    tUnknownListNode* head;
    tUnknownListNode* tail;
    int count;
} tUnknownList;

// Takes the first node off a list; null when it is empty.
tUnknownListNode* SNDLINKI_pop(tUnknownList* list)
{
    tUnknownListNode* node = list->head;
    if (node) {
        list->head = node->next;
        if (list->head == 0) {
            list->tail = 0;
        } else {
            list->head->prev = 0;
        }
        list->count--;
    }
    return node;
}
#endif
