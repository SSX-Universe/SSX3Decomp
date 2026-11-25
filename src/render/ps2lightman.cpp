#include "common.h"
#include "bx/memman.h"
#include "render/ps2lightman.h"

INCLUDE_ASM("render/ps2lightman", GetLightObj__12cPS2LightMani);
#ifdef SKIP_ASM
cLightInst** cPS2LightMan::GetLightObj(int index)
{
    return &m_pLights[index];
}
#endif

INCLUDE_ASM("render/ps2lightman", Init__12cPS2LightMani);
#ifdef SKIP_ASM
void cPS2LightMan::Init(int numLights)
{
    m_iStartDynLight = numLights;
    m_iDynLight = 0;
    m_iMaxLights = numLights + 50;
    m_pLights = new ("LightInst", 0, 0) cLightInst*[numLights + 50];
}
#endif

INCLUDE_ASM("render/ps2lightman", Purge__12cPS2LightMan);
#ifdef SKIP_ASM
void cPS2LightMan::Purge()
{
    delete[] m_pLights;
}
#endif

