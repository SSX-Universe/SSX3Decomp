#include "common.h"
#include "ui/uimenu.h"

INCLUDE_ASM("_Unknown/func_00397A68", traverseRecurse__5cListP13cListOperator);
#ifdef SKIP_ASM
void* cList::traverseRecurse(cListOperator* op)
{
    cListNode* node = mStart.next();
    while (node->next() != node) {
        cListNode* nextNode = node->next();
        void* result = node->traverseRecurse(op);
        if (result) {
            return result;
        }
        node = nextNode;
    }
    return 0;
}
#endif
