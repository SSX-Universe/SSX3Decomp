// Out-of-line copies of the inlines in uithing.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/uithing_3A4D40.
#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("inline/uithing_3A4D70", onListNode__15cListOpSetFocusP9cListNode);
#ifdef SKIP_ASM
void* cListOpSetFocus::onListNode(cListNode* pNode)
{
    static_cast<cUIThing*>(pNode)->setFocus(mFocus);
    return 0;
}
#endif
