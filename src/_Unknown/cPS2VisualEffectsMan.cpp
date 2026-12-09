#include "common.h"
#include "_Unknown/cVisualEffect.h"
#include "visualfx/visualeffectsman.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3B88[] = "Plants";
char D_004A3B90[] = "Shadow";
char D_004A3B98[] = "Flags";
char D_004A3BA0[] = "Tube";
#endif

INCLUDE_ASM("_Unknown/cPS2VisualEffectsMan", __20cPS2VisualEffectsMan);

INCLUDE_ASM("_Unknown/cPS2VisualEffectsMan", _$_20cPS2VisualEffectsMan);
#ifdef SKIP_ASM
// Deletes every effect through cVisualEffect's virtual destructor, in member order.
cPS2VisualEffectsMan::~cPS2VisualEffectsMan()
{
    delete reinterpret_cast<cVisualEffect*>(m_RenderToggles);
    delete reinterpret_cast<cVisualEffect*>(m_VisualEffectsTest);
    delete reinterpret_cast<cVisualEffect*>(m_LightGlow);
    delete reinterpret_cast<cVisualEffect*>(m_Plants);
    delete reinterpret_cast<cVisualEffect*>(m_DepthFog);
    delete reinterpret_cast<cVisualEffect*>(m_HeightFog);
    delete reinterpret_cast<cVisualEffect*>(m_DetailSystem);
    delete reinterpret_cast<cVisualEffect*>(m_ScreenTint);
    delete reinterpret_cast<cVisualEffect*>(m_Shadow);
    delete reinterpret_cast<cVisualEffect*>(m_SnowSurface);
    delete reinterpret_cast<cVisualEffect*>(m_BoardTrail);
    delete reinterpret_cast<cVisualEffect*>(m_Flags);
    delete reinterpret_cast<cVisualEffect*>(m_PowerUpFXToggles);
    delete reinterpret_cast<cVisualEffect*>(m_SnowfallToggles);
    delete reinterpret_cast<cVisualEffect*>(m_SplashToggles);
    delete reinterpret_cast<cVisualEffect*>(m_Tube);
    delete reinterpret_cast<cVisualEffect*>(m_PathArrow);
}
#endif

INCLUDE_ASM("_Unknown/cPS2VisualEffectsMan", update__20cPS2VisualEffectsMan);

INCLUDE_ASM("_Unknown/cPS2VisualEffectsMan", render__20cPS2VisualEffectsMan);
#ifdef SKIP_ASM
// Renders every effect, in member order (they all share cVisualEffect's virtual interface).
void cPS2VisualEffectsMan::render()
{
    reinterpret_cast<cVisualEffect*>(m_RenderToggles)->render();
    reinterpret_cast<cVisualEffect*>(m_VisualEffectsTest)->render();
    reinterpret_cast<cVisualEffect*>(m_LightGlow)->render();
    reinterpret_cast<cVisualEffect*>(m_Plants)->render();
    reinterpret_cast<cVisualEffect*>(m_DepthFog)->render();
    reinterpret_cast<cVisualEffect*>(m_HeightFog)->render();
    reinterpret_cast<cVisualEffect*>(m_DetailSystem)->render();
    reinterpret_cast<cVisualEffect*>(m_ScreenTint)->render();
    reinterpret_cast<cVisualEffect*>(m_Shadow)->render();
    reinterpret_cast<cVisualEffect*>(m_SnowSurface)->render();
    reinterpret_cast<cVisualEffect*>(m_BoardTrail)->render();
    reinterpret_cast<cVisualEffect*>(m_Flags)->render();
    reinterpret_cast<cVisualEffect*>(m_PowerUpFXToggles)->render();
    reinterpret_cast<cVisualEffect*>(m_SnowfallToggles)->render();
    reinterpret_cast<cVisualEffect*>(m_SplashToggles)->render();
    reinterpret_cast<cVisualEffect*>(m_Tube)->render();
    reinterpret_cast<cVisualEffect*>(m_PathArrow)->render();
}
#endif
