// Out-of-line copies of the inlines in fesound.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/tUnknownFEUISound.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fesound.h"
#endif
#include "fe/fesound.h"

INCLUDE_ASM("inline/fesound_1E0780", _$_8cOVSound);

INCLUDE_ASM("inline/fesound_1E0780", soundInitialize__8cOVSound);

INCLUDE_ASM("inline/fesound_1E0780", soundShutdown__8cOVSound);
