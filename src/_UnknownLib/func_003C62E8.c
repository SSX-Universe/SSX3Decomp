#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C62E8", SNDLINKI_pop);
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

// Takes the first node off a list; null when it is empty.
tListNode* SNDLINKI_pop(tList* list)
{
    tListNode* node = list->head;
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
