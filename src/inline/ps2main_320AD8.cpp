// Out-of-line copies of the inlines in ps2main.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow bx/appman.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ps2main.h"
#endif
#include "bx/ps2main.h"
#include "eekernel.h"
#include "bx/appmodule.h"

INCLUDE_ASM("inline/ps2main_320AD8", _$_16cPS2ExecutionMan);

INCLUDE_ASM("inline/ps2main_320AD8", getCurrentThreadId__16cPS2ExecutionMan);
