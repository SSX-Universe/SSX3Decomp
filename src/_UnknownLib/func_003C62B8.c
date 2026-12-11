#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C62B8", SNDLINKI_pushtail);
#ifdef SKIP_ASM
typedef struct tListNode {
    struct tListNode* next;
    struct tListNode* prev;
} tListNode;

typedef struct {
    tListNode* head;
    tListNode* tail;
    int count;
} tList;

// Appends a node to a list.
void SNDLINKI_pushtail(tList* list, tListNode* node)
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
