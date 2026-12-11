#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C6320", SNDLINKI_remove);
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

// Takes a node off a list.
void SNDLINKI_remove(tList* list, tListNode* node)
{
    if (node == list->head) {
        list->head = node->next;
    }
    if (node == list->tail) {
        list->tail = node->prev;
    }
    if (node->prev) {
        node->prev->next = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;
    }
    list->count--;
}
#endif
