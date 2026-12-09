// Out-of-line copies of the inlines in ps2lightman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow render/ps2lightman.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ps2lightman.h"
#endif
#include "render/ps2lightman.h"

INCLUDE_ASM("inline/ps2lightman_394D30", SetAmbient__12cPS2LightManRC5tARGB);

INCLUDE_ASM("inline/ps2lightman_394D30", LoadLight__12cPS2LightManii);

INCLUDE_ASM("inline/ps2lightman_394D30", SetChannel__12cPS2LightManii);

INCLUDE_ASM("inline/ps2lightman_394D30", ClearChannel__12cPS2LightMani);
