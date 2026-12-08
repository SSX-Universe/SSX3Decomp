// Out-of-line copies of the inlines in fesound.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/tUnknownFEUISound.
#include "common.h"
#include "fe/fesound.h"

INCLUDE_ASM("inline/fesound_1E0780", _$_8cOVSound);
#ifdef SKIP_ASM
cOVSound::~cOVSound() {}
#endif

INCLUDE_ASM("inline/fesound_1E0780", soundInitialize__8cOVSound);
#ifdef SKIP_ASM
void cOVSound::soundInitialize() {}
#endif

INCLUDE_ASM("inline/fesound_1E0780", soundShutdown__8cOVSound);
#ifdef SKIP_ASM
void cOVSound::soundShutdown() {}
#endif
