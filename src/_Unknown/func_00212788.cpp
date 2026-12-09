#include "common.h"
#include "bx/bxlist.h"

INCLUDE_ASM("_Unknown/func_00212788", func_00212788__FP12tUnknownList);
#ifdef SKIP_ASM
// Empties a list: deletes every node and leaves the head node linked to itself (the STL list clear).
void func_00212788(tUnknownList* self)
{
    tUnknownListNode* node = self->Head->Next;
    while (node != self->Head) {
        tUnknownListNode* dead = node;
        node = node->Next;
        delete (void*)dead;
    }
    self->Head->Next = self->Head;
    self->Head->Prev = self->Head;
}
#endif
