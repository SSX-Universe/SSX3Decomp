#include "common.h"
#include "fe/festateprofileselect.h"

INCLUDE_ASM("_Unknown/func_001DE1F0", _$_21cFEStateProfileSelect);

#ifdef SKIP_ASM
// Retail stores cFEState vtable (_vt$8cFEState, 0x0046D0D0) and calls ~cUIState: this copy is the inline ~cFEState
// expanded out of line, which an empty derived destructor compiles to.
cFEStateProfileSelect::~cFEStateProfileSelect() {}
#endif
