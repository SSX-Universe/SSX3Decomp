// Out-of-line copies of the inlines in lightman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/ps2bezierman_394BC0.
#include "common.h"
#include "render/lightman.h"

INCLUDE_ASM("inline/lightman_394C40", getTheLightMan__9cLightMan);
#ifdef SKIP_ASM
cLightMan* cLightMan::getTheLightMan()
{
    return TheLightMan;
}
#endif

INCLUDE_ASM("inline/lightman_394C40", CreateAmbient__9cLightManiRC5tARGBf);
#ifdef SKIP_ASM
void cLightMan::CreateAmbient(int index, const tARGB& colour, float intensity)
{
}
#endif

INCLUDE_ASM("inline/lightman_394C40", LoadLight__9cLightManii);
#ifdef SKIP_ASM
void cLightMan::LoadLight(int light, int channel)
{
}
#endif

INCLUDE_ASM("inline/lightman_394C40", SetChannel__9cLightManii);
#ifdef SKIP_ASM
void cLightMan::SetChannel(int light, int channel)
{
}
#endif

INCLUDE_ASM("inline/lightman_394C40", ClearChannel__9cLightMani);
#ifdef SKIP_ASM
void cLightMan::ClearChannel(int channel)
{
}
#endif
