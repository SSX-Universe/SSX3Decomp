// Out-of-line copies of the inlines in uithing.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/uithing_3A4CD0.
#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("inline/uithing_3A4D00", onListNode__14cListOpOnInputP9cListNode);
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
