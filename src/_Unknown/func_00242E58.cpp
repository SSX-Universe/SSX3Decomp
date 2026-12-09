#include "common.h"

INCLUDE_ASM("_Unknown/func_00242E58", func_00242E58__FP12tUnknownList);
#ifdef SKIP_ASM
// A node of a circular doubly linked list (an STL list's, no source names).
struct tUnknownListNode {
    /* 0x0 */ tUnknownListNode* Next;
    /* 0x4 */ tUnknownListNode* Prev;
};

struct tUnknownList {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ tUnknownListNode* Head; // the sentinel node
};

// Unnamed (devvy: stlList_clear): frees every node after the sentinel, then links the sentinel to itself.
void func_00242E58(tUnknownList* list)
{
    tUnknownListNode* node = list->Head->Next;
    while (node != list->Head) {
        tUnknownListNode* next = node->Next;
        operator delete(node);
        node = next;
    }
    list->Head->Next = list->Head;
    list->Head->Prev = list->Head;
}
#endif
