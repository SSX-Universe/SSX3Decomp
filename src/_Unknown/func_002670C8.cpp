#include "common.h"

INCLUDE_ASM("_Unknown/func_002670C8", func_002670C8__FP12tUnknownList);
#ifdef SKIP_ASM
struct tUnknownListNode {
    tUnknownListNode* next;
    tUnknownListNode* prev;
};
// A list whose head node is at +0x4 (the shape of an SGI STL list; its other members are unknown).
struct tUnknownList {
    int Unknown0;
    tUnknownListNode* head;
};

// Empties a list: deletes every node and leaves the head node linked to itself (the STL list clear).
void func_002670C8(tUnknownList* self)
{
    tUnknownListNode* node = self->head->next;
    while (node != self->head) {
        tUnknownListNode* dead = node;
        node = node->next;
        delete (void*)dead;
    }
    self->head->next = self->head;
    self->head->prev = self->head;
}
#endif
