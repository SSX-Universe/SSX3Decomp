// Out-of-line copies of the inlines in ps2lightman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow render/ps2lightman.
#include "common.h"
#include "render/ps2lightman.h"

INCLUDE_ASM("inline/ps2lightman_394D30", SetAmbient__12cPS2LightManRC5tARGB);
#ifdef SKIP_ASM
void cPS2LightMan::SetAmbient(const tARGB& colour)
{
}
#endif

INCLUDE_ASM("inline/ps2lightman_394D30", LoadLight__12cPS2LightManii);
#ifdef SKIP_ASM
void cPS2LightMan::LoadLight(int light, int channel)
{
}
#endif

INCLUDE_ASM("inline/ps2lightman_394D30", SetChannel__12cPS2LightManii);
#ifdef SKIP_ASM
void cPS2LightMan::SetChannel(int light, int channel)
{
}
#endif

INCLUDE_ASM("inline/ps2lightman_394D30", ClearChannel__12cPS2LightMani);
#ifdef SKIP_ASM
void cPS2LightMan::ClearChannel(int channel)
{
}
#endif
