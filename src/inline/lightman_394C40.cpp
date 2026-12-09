// Out-of-line copies of the inlines in lightman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/ps2bezierman_394BC0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "lightman.h"
#endif
#include "render/lightman.h"

INCLUDE_ASM("inline/lightman_394C40", getTheLightMan__9cLightMan);

INCLUDE_ASM("inline/lightman_394C40", CreateAmbient__9cLightManiRC5tARGBf);

INCLUDE_ASM("inline/lightman_394C40", LoadLight__9cLightManii);

INCLUDE_ASM("inline/lightman_394C40", SetChannel__9cLightManii);

INCLUDE_ASM("inline/lightman_394C40", ClearChannel__9cLightMani);
