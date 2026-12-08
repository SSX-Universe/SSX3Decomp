// Out-of-line copies of the inlines in festaterewards.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cFEStateCharEquip_1DF9B0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festaterewards.h"
#endif
#include "fe/festaterewards.h"

// The default constructor (never called).
INCLUDE_ASM("inline/festaterewards_1DF9D8", __25cFEStateRewardGalleryBase);

// An inline destructor (fe/festaterewards.h); this is its out-of-line copy.
INCLUDE_ASM("inline/festaterewards_1DF9D8", _$_25cFEStateRewardGalleryBase);
