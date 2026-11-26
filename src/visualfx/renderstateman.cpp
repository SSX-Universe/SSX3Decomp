#include "common.h"
#include <string.h>
#include "visualfx/renderstateman.h"
#include "render/irradiance.h"

INCLUDE_ASM("visualfx/renderstateman", purge__15cRenderStateMan);

INCLUDE_ASM("visualfx/renderstateman", init__15cRenderStateMan);

INCLUDE_ASM("visualfx/renderstateman", func_002ED1D0);

INCLUDE_ASM("visualfx/renderstateman", func_002ED338);

INCLUDE_ASM("visualfx/renderstateman", update__15cRenderStateMan19eRenderStateQueryIdfff);

INCLUDE_ASM("visualfx/renderstateman", calculatePatchColour__15cRenderStateManP12tPatchRecordffR5tARGBT4);

INCLUDE_ASM("visualfx/renderstateman", calculateIrradianceBlend__15cRenderStateManRC5tARGB);

INCLUDE_ASM("visualfx/renderstateman", getIrradiance__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
cIrradiance& cRenderStateMan::getIrradiance(eRenderStateQueryId id)
{
    return m_state[id].m_irradiance;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", resolveIrradianceName__15cRenderStateManR12tWPNameField);
#ifdef SKIP_ASM
void cRenderStateMan::resolveIrradianceName(tWPNameField& name)
{
    name.m_resolved.m_nameId = cIrradianceDataBase::TheDataBase.GetIDByName(name.m_name);
    name.m_resolved.m_resolvedTag = tWPNameField::kResolved;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", Irradiance__15cRenderStateManRC12tWPNameField);

INCLUDE_ASM("visualfx/renderstateman", SunPitchOffset__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SunPitchOffset(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[5]->m_data;
    return data->SunPitchOffset();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SunYawOffset__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SunYawOffset(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[5]->m_data;
    return data->SunYawOffset();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SunColorR__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SunColorG__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SunColorB__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SunIntensity__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SunType__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", LensIntensity__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SunRadius__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", func_002EE2F8);

INCLUDE_ASM("visualfx/renderstateman", LightIrradiance__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
cIrradiance& cRenderStateMan::LightIrradiance(eRenderStateQueryId id)
{
    return Irradiance(LightIrradianceName(id));
}
#endif

INCLUDE_ASM("visualfx/renderstateman", func_002EE340);

INCLUDE_ASM("visualfx/renderstateman", TunnelIrradiance__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
cIrradiance& cRenderStateMan::TunnelIrradiance(eRenderStateQueryId id)
{
    return Irradiance(TunnelIrradianceName(id));
}
#endif

INCLUDE_ASM("visualfx/renderstateman", func_002EE390);

INCLUDE_ASM("visualfx/renderstateman", DrawDistance__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SkyBoxRotation__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SnowIntensity__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", FlakeSize__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", WindIntensity__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", WindRotation__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SnowFlurries__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SnowFluffItensity__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SnowFluffWindIntensity__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SnowGravityMultiplier__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", func_002EE6F0);

INCLUDE_ASM("visualfx/renderstateman", LightningChance__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SnowFlakeColourA__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SnowFlakeColourR__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowFlakeColourR(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->SnowFlakeColourR();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", cRenderStateMan_SnowFlakeColourG);

INCLUDE_ASM("visualfx/renderstateman", cRenderStateMan_SnowFlakeColourB);

INCLUDE_ASM("visualfx/renderstateman", SnowFluffColourA__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SnowFluffColourR__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SnowFluffColourG__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SnowFluffColourB__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", FogDensity__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", FogNear__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", FogFar__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", FogColourR__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", FogColourG__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", FogColourB__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", ScreenTintScaleR__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", ScreenTintScaleG__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", ScreenTintScaleB__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", ScreenTintOffsetR__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", ScreenTintOffsetG__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", ScreenTintOffsetB__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", LightGlowCutoff__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", LightGlowCutoffScale__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", LightGlowCopyIntensity__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", LightGlowSourceIntensity__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", LightGlowFrameIntensity__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", LightGlowBlend2__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", LightGlowBlend3__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", func_002EEFA8);

INCLUDE_ASM("visualfx/renderstateman", AmbientLightIntensityOffset__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", SnowSparkleDensity__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", PlayerWindIntensity__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", LightIrradianceName__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", func_002EF140);

INCLUDE_ASM("visualfx/renderstateman", TunnelIrradianceName__15cRenderStateMan19eRenderStateQueryId);

INCLUDE_ASM("visualfx/renderstateman", func_002EF1F0);

INCLUDE_ASM("visualfx/renderstateman", writeToReplayFrame__15cRenderStateManP15cReplayFramePtr);

INCLUDE_ASM("visualfx/renderstateman", cRenderStateMan_readFromReplayFrame);

INCLUDE_ASM("visualfx/renderstateman", setInNIS__15cRenderStateManb);
#ifdef SKIP_ASM
// The plants only sway during an in-game sequence.
void cRenderStateMan::setInNIS(bool inNIS)
{
    m_inNIS = inNIS;
    cPlants::Enable() = inNIS != 0;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", setCustomIrradiance__15cRenderStateManPCc);
#ifdef SKIP_ASM
void cRenderStateMan::setCustomIrradiance(const char* name)
{
    if (name == 0) {
        m_hasCustomIrradiance = false;
    } else {
        strcpy(m_customIrradiance, name);
        m_hasCustomIrradiance = true;
    }
}
#endif

