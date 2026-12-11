#include "common.h"
#include "bx/bxlist.h"

INCLUDE_ASM("_Unknown/func_002670C8", func_002670C8__FP5tList);
#ifdef SKIP_ASM
// Empties a list: deletes every node and leaves the head node linked to itself (the STL list clear).
void func_002670C8(tList* self)
{
    tListNode* node = self->Head->Next;
    while (node != self->Head) {
        tListNode* dead = node;
        node = node->Next;
        delete (void*)dead;
    }
    self->Head->Next = self->Head;
    self->Head->Prev = self->Head;
}
#endif
