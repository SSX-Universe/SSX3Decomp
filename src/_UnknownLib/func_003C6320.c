#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C6320", SNDLINKI_remove);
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

// Takes a node off a list.
void SNDLINKI_remove(tUnknownList* list, tUnknownListNode* node)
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
