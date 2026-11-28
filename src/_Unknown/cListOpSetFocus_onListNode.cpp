#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cListOpSetFocus_onListNode", onListNode__15cListOpSetFocusP9cListNode);
#ifdef SKIP_ASM
void* cListOpSetFocus::onListNode(cListNode* pNode)
{
    static_cast<cUIThing*>(pNode)->setFocus(mFocus);
    return 0;
}
#endif
