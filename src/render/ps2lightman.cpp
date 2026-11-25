#include "common.h"
#include "render/ps2lightman.h"

INCLUDE_ASM("render/ps2lightman", GetLightObj__12cPS2LightMani);
#ifdef SKIP_ASM
cLightInst** cPS2LightMan::GetLightObj(int index)
{
    return &m_pLights[index];
}
#endif

INCLUDE_ASM("render/ps2lightman", Init__12cPS2LightMani);

INCLUDE_ASM("render/ps2lightman", Purge__12cPS2LightMan);
#ifdef SKIP_ASM
void cPS2LightMan::Purge()
{
    delete[] m_pLights;
}
#endif

