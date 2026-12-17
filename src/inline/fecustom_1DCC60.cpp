// Out-of-line copies of the inlines in fecustom.h (see docs/decomp_workflow.md, "Inline copies").
// cFECustom's default constructor, destructor, onUpdate and setProfileLaunchScreen, emitted with the front end's vtables. In retail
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

INCLUDE_ASM("inline/fecustom_1DCC60", setProfileLaunchScreen__9cFECustomUi);
