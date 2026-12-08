// Out-of-line copies of the inlines in uitext.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_003A5D60.
#include "common.h"
#include "ui/uitext.h"

INCLUDE_ASM("inline/uitext_3A5DA8", _$_7cUIText);
#ifdef SKIP_ASM
cUIText::~cUIText()
{
    deleteText();
}
#endif

INCLUDE_ASM("inline/uitext_3A5DA8", getType__7cUIText);
#ifdef SKIP_ASM
char cUIText::getType()
{
    return 0x17;
}
#endif
