// Out-of-line copies of the inlines in ps2lightman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/lightman_394C40.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ps2lightman.h"
#endif
#include "render/ps2lightman.h"
#include "bx/memman.h"

// Implicit destructor (it only calls cLightMan's, with no vtable store), emitted here with the class.
INCLUDE_ASM("inline/ps2lightman_394C68", _$_12cPS2LightMan);

INCLUDE_ASM("inline/ps2lightman_394C68", GetLightObj__12cPS2LightMani);

INCLUDE_ASM("inline/ps2lightman_394C68", Init__12cPS2LightMani);
#ifdef SKIP_ASM
// Kept in this unit: GCC 2.95 emits the "LightInst" string of an inline body into the .rodata of every unit
// that includes the header (render/ps2lightman's grows by 12 bytes).
void cPS2LightMan::Init(int numLights)
{
    m_iStartDynLight = numLights;
    m_iDynLight = 0;
    m_iMaxLights = numLights + 50;
    m_pLights = new ("LightInst", 0, 0) cLightInst[numLights + 50];
}
#endif

INCLUDE_ASM("inline/ps2lightman_394C68", Purge__12cPS2LightMan);

INCLUDE_ASM("inline/ps2lightman_394C68", ResetDynamicLights__12cPS2LightMan);

INCLUDE_ASM("inline/ps2lightman_394C68", GetDynamicLight__12cPS2LightMan);

INCLUDE_ASM("inline/ps2lightman_394C68", SetAmbient__12cPS2LightManRC5tARGB);

INCLUDE_ASM("inline/ps2lightman_394C68", LoadLight__12cPS2LightManii);

INCLUDE_ASM("inline/ps2lightman_394C68", SetChannel__12cPS2LightManii);

INCLUDE_ASM("inline/ps2lightman_394C68", ClearChannel__12cPS2LightMani);
