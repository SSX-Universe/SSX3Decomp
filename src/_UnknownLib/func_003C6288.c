#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C6288", SNDLINKI_push);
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

// Puts a node at the front of a list.
void SNDLINKI_push(tList* list, tListNode* node)
{
    node->next = list->head;
    node->prev = 0;
    if (list->head) {
        list->head->prev = node;
    } else {
        list->tail = node;
    }
    list->head = node;
    list->count++;
}
#endif
