// Out-of-line copies of the inlines in uithing.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cListOpOnInput_onListNode.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uithing.h"
#endif
#include "ui/uithing.h"

// The implicit destructor's out-of-line copy (#pragma implementation of ui/uithing.h).
INCLUDE_ASM("inline/uithing_3A4D40", _$_15cListOpSetFocus);
