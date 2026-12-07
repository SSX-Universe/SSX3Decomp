#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C6288", func_003C6288);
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

// Puts a node at the front of a list.
void func_003C6288(tUnknownList* list, tUnknownListNode* node)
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
