// Out-of-line copies of the inlines in festateprofileselect.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_001DE1B8.
#include "common.h"
#include "fe/festateprofileselect.h"

INCLUDE_ASM("inline/festateprofileselect_1DE1F0", _$_21cFEStateProfileSelect);
#ifdef SKIP_ASM
// Retail stores cFEState vtable (_vt$8cFEState, 0x0046D0D0) and calls ~cUIState: this copy is the inline ~cFEState
// expanded out of line, which an empty derived destructor compiles to.
cFEStateProfileSelect::~cFEStateProfileSelect() {}
#endif
