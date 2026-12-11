// Out-of-line copies of the inlines in fecustom.h (see docs/decomp_workflow.md, "Inline copies").
// cFECustom's default constructor, destructor and onUpdate, emitted with the front end's vtables. In retail
// they follow inline/uiengine_1DCBD8.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fecustom.h"
#endif
#include "fe/fecustom.h"

INCLUDE_ASM("inline/fecustom_1DCC60", __9cFECustom);

INCLUDE_ASM("inline/fecustom_1DCC60", _$_9cFECustom);

// Slot 2 of _vt$9cFECustom; does nothing.
INCLUDE_ASM("inline/fecustom_1DCC60", onUpdate__9cFECustom);

INCLUDE_ASM("inline/fecustom_1DCC60", func_001DCCB0__FPci);
#ifdef SKIP_ASM
// Stores its second argument at +0xc of the first (a member setter; the class is not known).
void func_001DCCB0(char* self, int value)
{
    *reinterpret_cast<int*>(self + 0xc) = value;
}
#endif
