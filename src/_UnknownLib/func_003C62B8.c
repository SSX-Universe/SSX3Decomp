#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C62B8", func_003C62B8);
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

// Appends a node to a list.
void func_003C62B8(tUnknownList* list, tUnknownListNode* node)
{
    node->next = 0;
    node->prev = list->tail;
    if (list->tail) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    list->tail = node;
    list->count++;
}
#endif
