// Out-of-line copies of the inlines in uiinput.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/fereal_1DCCD8.
#include "common.h"
#include "ui/uiinput.h"

INCLUDE_ASM("inline/uiinput_1DCCF8", setKey__8cUIInputi);
#ifdef SKIP_ASM
void cUIInput::setKey(int key)
{
    mKey = key;
}
#endif
