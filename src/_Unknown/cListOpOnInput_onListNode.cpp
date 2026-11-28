#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cListOpOnInput_onListNode", onListNode__14cListOpOnInputP9cListNode);
#ifdef SKIP_ASM
// Stops the traversal at the first node that takes the input.
void* cListOpOnInput::onListNode(cListNode* pNode)
{
    if (static_cast<cUIThing*>(pNode)->onInput(mpInput)) {
        return pNode;
    }
    return 0;
}
#endif
