#include "common.h"
#include "confman/cfm_sav.h"
#include "world/world.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "eamath.h"
#include "worldpainter/wpingamedata.h"
#include "replay/frameptr.h"
#include "worldpainter/worldpainterquery.h"
#include "worldpainter/worldpainterman.h"
#include "bx/memman.h"
#include "worldpainter/worldpainterman.h"
#include "worldpainter/worldpainterquery.h"

// tWPInGameData's base getters. The PSP debug build's body is a bxFailAssert followed by `move v0, zero`:
// an assert and a null-reference return. Retail has the assert compiled out, leaving only the return.
cWorldPainterQuery* cWorldPainterQuery::m_queryListStart = 0;

INCLUDE_ASM("worldpainter/worldpainterquery", Type__13tWPInGameData);
#ifdef SKIP_ASM
const int& tWPInGameData::Type()
{
    return *(const int*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", Value__13tWPInGameData);
#ifdef SKIP_ASM
const int& tWPInGameData::Value()
{
    return *(const int*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", MixPreset__13tWPInGameData);
#ifdef SKIP_ASM
const int& tWPInGameData::MixPreset()
{
    return *(const int*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", BankID__13tWPInGameData);
#ifdef SKIP_ASM
const int& tWPInGameData::BankID()
{
    return *(const int*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SpeechID__13tWPInGameData);
#ifdef SKIP_ASM
const int& tWPInGameData::SpeechID()
{
    return *(const int*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", DrawDistance__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::DrawDistance()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FogDensity__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::FogDensity()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FogNear__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::FogNear()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FogFar__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::FogFar()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FogColourR__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::FogColourR()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FogColourG__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::FogColourG()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FogColourB__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::FogColourB()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowCutoff__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::LightGlowCutoff()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowCutoffScale__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::LightGlowCutoffScale()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowCopyIntensity__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::LightGlowCopyIntensity()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowSourceIntensity__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::LightGlowSourceIntensity()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowFrameIntensity__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::LightGlowFrameIntensity()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowBlend2__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::LightGlowBlend2()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowBlend3__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::LightGlowBlend3()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ScreenTintScaleR__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::ScreenTintScaleR()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ScreenTintScaleG__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::ScreenTintScaleG()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ScreenTintScaleB__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::ScreenTintScaleB()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ScreenTintOffsetR__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::ScreenTintOffsetR()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ScreenTintOffsetG__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::ScreenTintOffsetG()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ScreenTintOffsetB__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::ScreenTintOffsetB()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SkyBoxRotation__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SkyBoxRotation()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunPitchOffset__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SunPitchOffset()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunYawOffset__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SunYawOffset()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunColorR__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SunColorR()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunColorG__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SunColorG()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunColorB__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SunColorB()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunIntensity__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SunIntensity()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunType__13tWPInGameData);
#ifdef SKIP_ASM
const int& tWPInGameData::SunType()
{
    return *(const int*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LensIntensity__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::LensIntensity()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunRadius__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SunRadius()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowSparkleDensity__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowSparkleDensity()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightIrradianceName__13tWPInGameData);
#ifdef SKIP_ASM
const tWPNameField& tWPInGameData::LightIrradianceName()
{
    return *(const tWPNameField*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ShadowIrradianceName__13tWPInGameData);
#ifdef SKIP_ASM
const tWPNameField& tWPInGameData::ShadowIrradianceName()
{
    return *(const tWPNameField*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", TunnelIrradianceName__13tWPInGameData);
#ifdef SKIP_ASM
const tWPNameField& tWPInGameData::TunnelIrradianceName()
{
    return *(const tWPNameField*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ObjectIrradianceName__13tWPInGameData);
#ifdef SKIP_ASM
const tWPNameField& tWPInGameData::ObjectIrradianceName()
{
    return *(const tWPNameField*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", AmbientLightIntensityOffset__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::AmbientLightIntensityOffset()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", RimLightIntensityOffset__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::RimLightIntensityOffset()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowIntensity__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowIntensity()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FlakeSize__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::FlakeSize()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", WindIntensity__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::WindIntensity()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", WindRotation__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::WindRotation()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", PlayerWindIntensity__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::PlayerWindIntensity()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", Temperature__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::Temperature()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFlurries__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowFlurries()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowGravityMultiplier__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowGravityMultiplier()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFluffItensity__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowFluffItensity()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFluffWindIntensity__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowFluffWindIntensity()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightningChance__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::LightningChance()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFlakeColourA__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowFlakeColourA()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFlakeColourR__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowFlakeColourR()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFlakeColourG__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowFlakeColourG()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFlakeColourB__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowFlakeColourB()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFluffColourA__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowFluffColourA()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFluffColourR__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowFluffColourR()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFluffColourG__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowFluffColourG()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFluffColourB__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::SnowFluffColourB()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", Level__13tWPInGameData);
#ifdef SKIP_ASM
const int& tWPInGameData::Level()
{
    return *(const int*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", PointRate__13tWPInGameData);
#ifdef SKIP_ASM
const float& tWPInGameData::PointRate()
{
    return *(const float*)0;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __26tWPInGameData_MusicTrigger);
#ifdef SKIP_ASM
tWPInGameData_MusicTrigger::tWPInGameData_MusicTrigger()
{
    m_wpTravelDistance = -99999.0f;
    m_Type = m_lastType = -1;
    m_Value = m_lastValue = -1;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __17tWPInGameData_Mix);
#ifdef SKIP_ASM
tWPInGameData_Mix::tWPInGameData_Mix()
{
    m_wpTravelDistance = -99999.0f;
    m_MixPreset = m_lastMixPreset = -1;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __22tWPInGameData_Ambience);
#ifdef SKIP_ASM
tWPInGameData_Ambience::tWPInGameData_Ambience()
{
    m_wpTravelDistance = -99999.0f;
    m_BankID = m_lastBankID = -1;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __20tWPInGameData_Speech);
#ifdef SKIP_ASM
tWPInGameData_Speech::tWPInGameData_Speech()
{
    m_wpTravelDistance = -99999.0f;
    m_SpeechID = m_lastSpeechID = -1;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __20tWPInGameData_Camera);
#ifdef SKIP_ASM
tWPInGameData_Camera::tWPInGameData_Camera()
{
    m_wpTravelDistance = -99999.0f;
    m_DrawDistance = m_lastDrawDistance = 30000.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __17tWPInGameData_Fog);
#ifdef SKIP_ASM
tWPInGameData_Fog::tWPInGameData_Fog()
{
    m_wpTravelDistance = -99999.0f;
    m_FogDensity = m_lastFogDensity = 0.0f;
    m_FogNear = m_lastFogNear = 3000.0f;
    m_FogFar = m_lastFogFar = 30000.0f;
    m_FogColourR = m_lastFogColourR = 0.43f;
    m_FogColourG = m_lastFogColourG = 0.55f;
    m_FogColourB = m_lastFogColourB = 0.71f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __23tWPInGameData_LightGlow);
#ifdef SKIP_ASM
tWPInGameData_LightGlow::tWPInGameData_LightGlow()
{
    m_wpTravelDistance = -99999.0f;
    m_LightGlowCutoff = m_lastLightGlowCutoff = 1.0f;
    m_LightGlowCutoffScale = m_lastLightGlowCutoffScale = 1.0f;
    m_LightGlowCopyIntensity = m_lastLightGlowCopyIntensity = 1.0f;
    m_LightGlowSourceIntensity = m_lastLightGlowSourceIntensity = 1.0f;
    m_LightGlowFrameIntensity = m_lastLightGlowFrameIntensity = 1.0f;
    m_LightGlowBlend2 = m_lastLightGlowBlend2 = 0.0f;
    m_LightGlowBlend3 = m_lastLightGlowBlend3 = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __24tWPInGameData_ScreenTint);
#ifdef SKIP_ASM
tWPInGameData_ScreenTint::tWPInGameData_ScreenTint()
{
    m_wpTravelDistance = -99999.0f;
    m_ScreenTintScaleR = m_lastScreenTintScaleR = 1.0f;
    m_ScreenTintScaleG = m_lastScreenTintScaleG = 1.0f;
    m_ScreenTintScaleB = m_lastScreenTintScaleB = 1.0f;
    m_ScreenTintOffsetR = m_lastScreenTintOffsetR = 0.0f;
    m_ScreenTintOffsetG = m_lastScreenTintOffsetG = 0.0f;
    m_ScreenTintOffsetB = m_lastScreenTintOffsetB = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __20tWPInGameData_SkyBox);
#ifdef SKIP_ASM
tWPInGameData_SkyBox::tWPInGameData_SkyBox()
{
    m_wpTravelDistance = -99999.0f;
    m_SkyBoxRotation = m_lastSkyBoxRotation = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __17tWPInGameData_Sun);
#ifdef SKIP_ASM
tWPInGameData_Sun::tWPInGameData_Sun()
{
    m_wpTravelDistance = -99999.0f;
    m_SunPitchOffset = m_lastSunPitchOffset = 0.0f;
    m_SunYawOffset = m_lastSunYawOffset = 0.0f;
    m_SunColorR = m_lastSunColorR = 1.0f;
    m_SunColorG = m_lastSunColorG = 1.0f;
    m_SunColorB = m_lastSunColorB = 1.0f;
    m_SunIntensity = m_lastSunIntensity = 1.0f;
    m_SunType = m_lastSunType = 0;
    m_LensIntensity = m_lastLensIntensity = 1.0f;
    m_SunRadius = m_lastSunRadius = 1.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __21tWPInGameData_Surface);
#ifdef SKIP_ASM
tWPInGameData_Surface::tWPInGameData_Surface()
{
    m_wpTravelDistance = -99999.0f;
    m_SnowSparkleDensity = m_lastSnowSparkleDensity = 1.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __22tWPInGameData_Lighting);
#ifdef SKIP_ASM
tWPInGameData_Lighting::tWPInGameData_Lighting()
{
    m_wpTravelDistance = -99999.0f;
    {
        tWPNameField name = kNullNameField;
        m_LightIrradianceName = m_lastLightIrradianceName = name;
    }
    {
        tWPNameField name = kNullNameField;
        m_ShadowIrradianceName = m_lastShadowIrradianceName = name;
    }
    {
        tWPNameField name = kNullNameField;
        m_TunnelIrradianceName = m_lastTunnelIrradianceName = name;
    }
    {
        tWPNameField name = kNullNameField;
        m_ObjectIrradianceName = m_lastObjectIrradianceName = name;
    }
    m_AmbientLightIntensityOffset = m_lastAmbientLightIntensityOffset = 1.0f;
    m_RimLightIntensityOffset = m_lastRimLightIntensityOffset = 0.75f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __21tWPInGameData_Weather);
#ifdef SKIP_ASM
tWPInGameData_Weather::tWPInGameData_Weather()
{
    m_wpTravelDistance = -99999.0f;
    m_SnowIntensity = m_lastSnowIntensity = 0.0f;
    m_FlakeSize = m_lastFlakeSize = 6.0f;
    m_WindIntensity = m_lastWindIntensity = 0.0f;
    m_WindRotation = m_lastWindRotation = 0.0f;
    m_PlayerWindIntensity = m_lastPlayerWindIntensity = 0.0f;
    m_Temperature = m_lastTemperature = 10.0f;
    m_SnowFlurries = m_lastSnowFlurries = 1.0f;
    m_SnowGravityMultiplier = m_lastSnowGravityMultiplier = 1.0f;
    m_SnowFluffItensity = m_lastSnowFluffItensity = 0.0f;
    m_SnowFluffWindIntensity = m_lastSnowFluffWindIntensity = 0.0f;
    m_LightningChance = m_lastLightningChance = 0.0f;
    m_SnowFlakeColourA = m_lastSnowFlakeColourA = 1.0f;
    m_SnowFlakeColourR = m_lastSnowFlakeColourR = 1.0f;
    m_SnowFlakeColourG = m_lastSnowFlakeColourG = 1.0f;
    m_SnowFlakeColourB = m_lastSnowFlakeColourB = 1.0f;
    m_SnowFluffColourA = m_lastSnowFluffColourA = 0.06f;
    m_SnowFluffColourR = m_lastSnowFluffColourR = 1.0f;
    m_SnowFluffColourG = m_lastSnowFluffColourG = 1.0f;
    m_SnowFluffColourB = m_lastSnowFluffColourB = 1.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", __20tWPInGameData_Danger);
#ifdef SKIP_ASM
tWPInGameData_Danger::tWPInGameData_Danger()
{
    m_wpTravelDistance = -99999.0f;
    m_Level = m_lastLevel = 0;
    m_PointRate = m_lastPointRate = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__26tWPInGameData_MusicTriggerPC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_MusicTrigger::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_MusicTrigger* other = static_cast<const tWPData_MusicTrigger*>(rhs);
    m_Type = blend * other->m_Type + inverse * m_Type;
    m_lastType = other->m_Type;
    m_Value = blend * other->m_Value + inverse * m_Value;
    m_lastValue = other->m_Value;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__17tWPInGameData_MixPC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_Mix::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_Mix* other = static_cast<const tWPData_Mix*>(rhs);
    m_MixPreset = blend * other->m_MixPreset + inverse * m_MixPreset;
    m_lastMixPreset = other->m_MixPreset;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__22tWPInGameData_AmbiencePC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_Ambience::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_Ambience* other = static_cast<const tWPData_Ambience*>(rhs);
    m_BankID = blend * other->m_BankID + inverse * m_BankID;
    m_lastBankID = other->m_BankID;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__20tWPInGameData_SpeechPC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_Speech::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_Speech* other = static_cast<const tWPData_Speech*>(rhs);
    m_SpeechID = blend * other->m_SpeechID + inverse * m_SpeechID;
    m_lastSpeechID = other->m_SpeechID;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__20tWPInGameData_CameraPC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_Camera::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_Camera* other = static_cast<const tWPData_Camera*>(rhs);
    m_DrawDistance = blend * other->m_DrawDistance + inverse * m_DrawDistance;
    m_lastDrawDistance = other->m_DrawDistance;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__17tWPInGameData_FogPC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_Fog::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_Fog* other = static_cast<const tWPData_Fog*>(rhs);
    m_FogDensity = blend * other->m_FogDensity + inverse * m_FogDensity;
    m_lastFogDensity = other->m_FogDensity;
    m_FogNear = blend * other->m_FogNear + inverse * m_FogNear;
    m_lastFogNear = other->m_FogNear;
    m_FogFar = blend * other->m_FogFar + inverse * m_FogFar;
    m_lastFogFar = other->m_FogFar;
    m_FogColourR = blend * other->m_FogColourR + inverse * m_FogColourR;
    m_lastFogColourR = other->m_FogColourR;
    m_FogColourG = blend * other->m_FogColourG + inverse * m_FogColourG;
    m_lastFogColourG = other->m_FogColourG;
    m_FogColourB = blend * other->m_FogColourB + inverse * m_FogColourB;
    m_lastFogColourB = other->m_FogColourB;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__23tWPInGameData_LightGlowPC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_LightGlow::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_LightGlow* other = static_cast<const tWPData_LightGlow*>(rhs);
    m_LightGlowCutoff = blend * other->m_LightGlowCutoff + inverse * m_LightGlowCutoff;
    m_lastLightGlowCutoff = other->m_LightGlowCutoff;
    m_LightGlowCutoffScale = blend * other->m_LightGlowCutoffScale + inverse * m_LightGlowCutoffScale;
    m_lastLightGlowCutoffScale = other->m_LightGlowCutoffScale;
    m_LightGlowCopyIntensity = blend * other->m_LightGlowCopyIntensity + inverse * m_LightGlowCopyIntensity;
    m_lastLightGlowCopyIntensity = other->m_LightGlowCopyIntensity;
    m_LightGlowSourceIntensity = blend * other->m_LightGlowSourceIntensity + inverse * m_LightGlowSourceIntensity;
    m_lastLightGlowSourceIntensity = other->m_LightGlowSourceIntensity;
    m_LightGlowFrameIntensity = blend * other->m_LightGlowFrameIntensity + inverse * m_LightGlowFrameIntensity;
    m_lastLightGlowFrameIntensity = other->m_LightGlowFrameIntensity;
    m_LightGlowBlend2 = blend * other->m_LightGlowBlend2 + inverse * m_LightGlowBlend2;
    m_lastLightGlowBlend2 = other->m_LightGlowBlend2;
    m_LightGlowBlend3 = blend * other->m_LightGlowBlend3 + inverse * m_LightGlowBlend3;
    m_lastLightGlowBlend3 = other->m_LightGlowBlend3;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__24tWPInGameData_ScreenTintPC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_ScreenTint::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_ScreenTint* other = static_cast<const tWPData_ScreenTint*>(rhs);
    m_ScreenTintScaleR = blend * other->m_ScreenTintScaleR + inverse * m_ScreenTintScaleR;
    m_lastScreenTintScaleR = other->m_ScreenTintScaleR;
    m_ScreenTintScaleG = blend * other->m_ScreenTintScaleG + inverse * m_ScreenTintScaleG;
    m_lastScreenTintScaleG = other->m_ScreenTintScaleG;
    m_ScreenTintScaleB = blend * other->m_ScreenTintScaleB + inverse * m_ScreenTintScaleB;
    m_lastScreenTintScaleB = other->m_ScreenTintScaleB;
    m_ScreenTintOffsetR = blend * other->m_ScreenTintOffsetR + inverse * m_ScreenTintOffsetR;
    m_lastScreenTintOffsetR = other->m_ScreenTintOffsetR;
    m_ScreenTintOffsetG = blend * other->m_ScreenTintOffsetG + inverse * m_ScreenTintOffsetG;
    m_lastScreenTintOffsetG = other->m_ScreenTintOffsetG;
    m_ScreenTintOffsetB = blend * other->m_ScreenTintOffsetB + inverse * m_ScreenTintOffsetB;
    m_lastScreenTintOffsetB = other->m_ScreenTintOffsetB;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__20tWPInGameData_SkyBoxPC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_SkyBox::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_SkyBox* other = static_cast<const tWPData_SkyBox*>(rhs);
    m_SkyBoxRotation = blend * other->m_SkyBoxRotation + inverse * m_SkyBoxRotation;
    m_lastSkyBoxRotation = other->m_SkyBoxRotation;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__17tWPInGameData_SunPC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_Sun::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_Sun* other = static_cast<const tWPData_Sun*>(rhs);
    m_SunPitchOffset = blend * other->m_SunPitchOffset + inverse * m_SunPitchOffset;
    m_lastSunPitchOffset = other->m_SunPitchOffset;
    m_SunYawOffset = blend * other->m_SunYawOffset + inverse * m_SunYawOffset;
    m_lastSunYawOffset = other->m_SunYawOffset;
    m_SunColorR = blend * other->m_SunColorR + inverse * m_SunColorR;
    m_lastSunColorR = other->m_SunColorR;
    m_SunColorG = blend * other->m_SunColorG + inverse * m_SunColorG;
    m_lastSunColorG = other->m_SunColorG;
    m_SunColorB = blend * other->m_SunColorB + inverse * m_SunColorB;
    m_lastSunColorB = other->m_SunColorB;
    m_SunIntensity = blend * other->m_SunIntensity + inverse * m_SunIntensity;
    m_lastSunIntensity = other->m_SunIntensity;
    m_SunType = blend * other->m_SunType + inverse * m_SunType;
    m_lastSunType = other->m_SunType;
    m_LensIntensity = blend * other->m_LensIntensity + inverse * m_LensIntensity;
    m_lastLensIntensity = other->m_LensIntensity;
    m_SunRadius = blend * other->m_SunRadius + inverse * m_SunRadius;
    m_lastSunRadius = other->m_SunRadius;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__21tWPInGameData_SurfacePC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_Surface::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_Surface* other = static_cast<const tWPData_Surface*>(rhs);
    m_SnowSparkleDensity = blend * other->m_SnowSparkleDensity + inverse * m_SnowSparkleDensity;
    m_lastSnowSparkleDensity = other->m_SnowSparkleDensity;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__22tWPInGameData_LightingPC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_Lighting::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_Lighting* other = static_cast<const tWPData_Lighting*>(rhs);
    m_LightIrradianceName = other->m_LightIrradianceName;
    m_ShadowIrradianceName = other->m_ShadowIrradianceName;
    m_TunnelIrradianceName = other->m_TunnelIrradianceName;
    m_ObjectIrradianceName = other->m_ObjectIrradianceName;
    m_AmbientLightIntensityOffset = blend * other->m_AmbientLightIntensityOffset + inverse * m_AmbientLightIntensityOffset;
    m_lastAmbientLightIntensityOffset = other->m_AmbientLightIntensityOffset;
    m_RimLightIntensityOffset = blend * other->m_RimLightIntensityOffset + inverse * m_RimLightIntensityOffset;
    m_lastRimLightIntensityOffset = other->m_RimLightIntensityOffset;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__21tWPInGameData_WeatherPC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_Weather::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_Weather* other = static_cast<const tWPData_Weather*>(rhs);
    m_SnowIntensity = blend * other->m_SnowIntensity + inverse * m_SnowIntensity;
    m_lastSnowIntensity = other->m_SnowIntensity;
    m_FlakeSize = blend * other->m_FlakeSize + inverse * m_FlakeSize;
    m_lastFlakeSize = other->m_FlakeSize;
    m_WindIntensity = blend * other->m_WindIntensity + inverse * m_WindIntensity;
    m_lastWindIntensity = other->m_WindIntensity;
    m_WindRotation = blend * other->m_WindRotation + inverse * m_WindRotation;
    m_lastWindRotation = other->m_WindRotation;
    m_PlayerWindIntensity = blend * other->m_PlayerWindIntensity + inverse * m_PlayerWindIntensity;
    m_lastPlayerWindIntensity = other->m_PlayerWindIntensity;
    m_Temperature = blend * other->m_Temperature + inverse * m_Temperature;
    m_lastTemperature = other->m_Temperature;
    m_SnowFlurries = blend * other->m_SnowFlurries + inverse * m_SnowFlurries;
    m_lastSnowFlurries = other->m_SnowFlurries;
    m_SnowGravityMultiplier = blend * other->m_SnowGravityMultiplier + inverse * m_SnowGravityMultiplier;
    m_lastSnowGravityMultiplier = other->m_SnowGravityMultiplier;
    m_SnowFluffItensity = blend * other->m_SnowFluffItensity + inverse * m_SnowFluffItensity;
    m_lastSnowFluffItensity = other->m_SnowFluffItensity;
    m_SnowFluffWindIntensity = blend * other->m_SnowFluffWindIntensity + inverse * m_SnowFluffWindIntensity;
    m_lastSnowFluffWindIntensity = other->m_SnowFluffWindIntensity;
    m_LightningChance = blend * other->m_LightningChance + inverse * m_LightningChance;
    m_lastLightningChance = other->m_LightningChance;
    m_SnowFlakeColourA = blend * other->m_SnowFlakeColourA + inverse * m_SnowFlakeColourA;
    m_lastSnowFlakeColourA = other->m_SnowFlakeColourA;
    m_SnowFlakeColourR = blend * other->m_SnowFlakeColourR + inverse * m_SnowFlakeColourR;
    m_lastSnowFlakeColourR = other->m_SnowFlakeColourR;
    m_SnowFlakeColourG = blend * other->m_SnowFlakeColourG + inverse * m_SnowFlakeColourG;
    m_lastSnowFlakeColourG = other->m_SnowFlakeColourG;
    m_SnowFlakeColourB = blend * other->m_SnowFlakeColourB + inverse * m_SnowFlakeColourB;
    m_lastSnowFlakeColourB = other->m_SnowFlakeColourB;
    m_SnowFluffColourA = blend * other->m_SnowFluffColourA + inverse * m_SnowFluffColourA;
    m_lastSnowFluffColourA = other->m_SnowFluffColourA;
    m_SnowFluffColourR = blend * other->m_SnowFluffColourR + inverse * m_SnowFluffColourR;
    m_lastSnowFluffColourR = other->m_SnowFluffColourR;
    m_SnowFluffColourG = blend * other->m_SnowFluffColourG + inverse * m_SnowFluffColourG;
    m_lastSnowFluffColourG = other->m_SnowFluffColourG;
    m_SnowFluffColourB = blend * other->m_SnowFluffColourB + inverse * m_SnowFluffColourB;
    m_lastSnowFluffColourB = other->m_SnowFluffColourB;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__20tWPInGameData_DangerPC7tWPDataf);
#ifdef SKIP_ASM
void tWPInGameData_Danger::blend(const tWPData* rhs, float blend)
{
    debugBlend();
    blend *= blend;
    float inverse = 1.0f - blend;
    const tWPData_Danger* other = static_cast<const tWPData_Danger*>(rhs);
    m_Level = blend * other->m_Level + inverse * m_Level;
    m_lastLevel = other->m_Level;
    m_PointRate = blend * other->m_PointRate + inverse * m_PointRate;
    m_lastPointRate = other->m_PointRate;
    debugBlend();
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__26tWPInGameData_MusicTrigger);
#ifdef SKIP_ASM
void tWPInGameData_MusicTrigger::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__22tWPInGameData_Ambience);
#ifdef SKIP_ASM
void tWPInGameData_Ambience::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__20tWPInGameData_Camera);
#ifdef SKIP_ASM
void tWPInGameData_Camera::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__20tWPInGameData_Danger);
#ifdef SKIP_ASM
void tWPInGameData_Danger::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__17tWPInGameData_Fog);
#ifdef SKIP_ASM
void tWPInGameData_Fog::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__23tWPInGameData_LightGlow);
#ifdef SKIP_ASM
void tWPInGameData_LightGlow::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__22tWPInGameData_Lighting);
#ifdef SKIP_ASM
void tWPInGameData_Lighting::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__17tWPInGameData_Mix);
#ifdef SKIP_ASM
void tWPInGameData_Mix::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__24tWPInGameData_ScreenTint);
#ifdef SKIP_ASM
void tWPInGameData_ScreenTint::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__20tWPInGameData_SkyBox);
#ifdef SKIP_ASM
void tWPInGameData_SkyBox::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__20tWPInGameData_Speech);
#ifdef SKIP_ASM
void tWPInGameData_Speech::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__17tWPInGameData_Sun);
#ifdef SKIP_ASM
void tWPInGameData_Sun::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__21tWPInGameData_Surface);
#ifdef SKIP_ASM
void tWPInGameData_Surface::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__21tWPInGameData_Weather);
#ifdef SKIP_ASM
void tWPInGameData_Weather::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__26tWPInGameData_MusicTriggerPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_MusicTrigger::isEqual(const tWPData* rhs)
{
    const tWPData_MusicTrigger* other = static_cast<const tWPData_MusicTrigger*>(rhs);
    if (m_Type != other->m_Type) {
        return false;
    }
    return m_Value == other->m_Value;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__17tWPInGameData_MixPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Mix::isEqual(const tWPData* rhs)
{
    const tWPData_Mix* other = static_cast<const tWPData_Mix*>(rhs);
    return m_MixPreset == other->m_MixPreset;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__22tWPInGameData_AmbiencePC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Ambience::isEqual(const tWPData* rhs)
{
    const tWPData_Ambience* other = static_cast<const tWPData_Ambience*>(rhs);
    return m_BankID == other->m_BankID;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__20tWPInGameData_SpeechPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Speech::isEqual(const tWPData* rhs)
{
    const tWPData_Speech* other = static_cast<const tWPData_Speech*>(rhs);
    return m_SpeechID == other->m_SpeechID;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__20tWPInGameData_CameraPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Camera::isEqual(const tWPData* rhs)
{
    const tWPData_Camera* other = static_cast<const tWPData_Camera*>(rhs);
    if (m_DrawDistance != other->m_DrawDistance) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__17tWPInGameData_FogPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Fog::isEqual(const tWPData* rhs)
{
    const tWPData_Fog* other = static_cast<const tWPData_Fog*>(rhs);
    if (m_FogDensity != other->m_FogDensity) {
        return false;
    }
    if (m_FogNear != other->m_FogNear) {
        return false;
    }
    if (m_FogFar != other->m_FogFar) {
        return false;
    }
    if (m_FogColourR != other->m_FogColourR) {
        return false;
    }
    if (m_FogColourG != other->m_FogColourG) {
        return false;
    }
    if (m_FogColourB != other->m_FogColourB) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__23tWPInGameData_LightGlowPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_LightGlow::isEqual(const tWPData* rhs)
{
    const tWPData_LightGlow* other = static_cast<const tWPData_LightGlow*>(rhs);
    if (m_LightGlowCutoff != other->m_LightGlowCutoff) {
        return false;
    }
    if (m_LightGlowCutoffScale != other->m_LightGlowCutoffScale) {
        return false;
    }
    if (m_LightGlowCopyIntensity != other->m_LightGlowCopyIntensity) {
        return false;
    }
    if (m_LightGlowSourceIntensity != other->m_LightGlowSourceIntensity) {
        return false;
    }
    if (m_LightGlowFrameIntensity != other->m_LightGlowFrameIntensity) {
        return false;
    }
    if (m_LightGlowBlend2 != other->m_LightGlowBlend2) {
        return false;
    }
    if (m_LightGlowBlend3 != other->m_LightGlowBlend3) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__24tWPInGameData_ScreenTintPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_ScreenTint::isEqual(const tWPData* rhs)
{
    const tWPData_ScreenTint* other = static_cast<const tWPData_ScreenTint*>(rhs);
    if (m_ScreenTintScaleR != other->m_ScreenTintScaleR) {
        return false;
    }
    if (m_ScreenTintScaleG != other->m_ScreenTintScaleG) {
        return false;
    }
    if (m_ScreenTintScaleB != other->m_ScreenTintScaleB) {
        return false;
    }
    if (m_ScreenTintOffsetR != other->m_ScreenTintOffsetR) {
        return false;
    }
    if (m_ScreenTintOffsetG != other->m_ScreenTintOffsetG) {
        return false;
    }
    if (m_ScreenTintOffsetB != other->m_ScreenTintOffsetB) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__20tWPInGameData_SkyBoxPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_SkyBox::isEqual(const tWPData* rhs)
{
    const tWPData_SkyBox* other = static_cast<const tWPData_SkyBox*>(rhs);
    if (m_SkyBoxRotation != other->m_SkyBoxRotation) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__17tWPInGameData_SunPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Sun::isEqual(const tWPData* rhs)
{
    const tWPData_Sun* other = static_cast<const tWPData_Sun*>(rhs);
    if (m_SunPitchOffset != other->m_SunPitchOffset) {
        return false;
    }
    if (m_SunYawOffset != other->m_SunYawOffset) {
        return false;
    }
    if (m_SunColorR != other->m_SunColorR) {
        return false;
    }
    if (m_SunColorG != other->m_SunColorG) {
        return false;
    }
    if (m_SunColorB != other->m_SunColorB) {
        return false;
    }
    if (m_SunIntensity != other->m_SunIntensity) {
        return false;
    }
    if (m_SunType != other->m_SunType) {
        return false;
    }
    if (m_LensIntensity != other->m_LensIntensity) {
        return false;
    }
    if (m_SunRadius != other->m_SunRadius) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__21tWPInGameData_SurfacePC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Surface::isEqual(const tWPData* rhs)
{
    const tWPData_Surface* other = static_cast<const tWPData_Surface*>(rhs);
    if (m_SnowSparkleDensity != other->m_SnowSparkleDensity) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__22tWPInGameData_LightingPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Lighting::isEqual(const tWPData* rhs)
{
    const tWPData_Lighting* other = static_cast<const tWPData_Lighting*>(rhs);
    if (m_LightIrradianceName != other->m_LightIrradianceName) {
        return false;
    }
    if (m_ShadowIrradianceName != other->m_ShadowIrradianceName) {
        return false;
    }
    if (m_TunnelIrradianceName != other->m_TunnelIrradianceName) {
        return false;
    }
    if (m_ObjectIrradianceName != other->m_ObjectIrradianceName) {
        return false;
    }
    if (m_AmbientLightIntensityOffset != other->m_AmbientLightIntensityOffset) {
        return false;
    }
    if (m_RimLightIntensityOffset != other->m_RimLightIntensityOffset) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__21tWPInGameData_WeatherPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Weather::isEqual(const tWPData* rhs)
{
    const tWPData_Weather* other = static_cast<const tWPData_Weather*>(rhs);
    if (m_SnowIntensity != other->m_SnowIntensity) {
        return false;
    }
    if (m_FlakeSize != other->m_FlakeSize) {
        return false;
    }
    if (m_WindIntensity != other->m_WindIntensity) {
        return false;
    }
    if (m_WindRotation != other->m_WindRotation) {
        return false;
    }
    if (m_PlayerWindIntensity != other->m_PlayerWindIntensity) {
        return false;
    }
    if (m_Temperature != other->m_Temperature) {
        return false;
    }
    if (m_SnowFlurries != other->m_SnowFlurries) {
        return false;
    }
    if (m_SnowGravityMultiplier != other->m_SnowGravityMultiplier) {
        return false;
    }
    if (m_SnowFluffItensity != other->m_SnowFluffItensity) {
        return false;
    }
    if (m_SnowFluffWindIntensity != other->m_SnowFluffWindIntensity) {
        return false;
    }
    if (m_LightningChance != other->m_LightningChance) {
        return false;
    }
    if (m_SnowFlakeColourA != other->m_SnowFlakeColourA) {
        return false;
    }
    if (m_SnowFlakeColourR != other->m_SnowFlakeColourR) {
        return false;
    }
    if (m_SnowFlakeColourG != other->m_SnowFlakeColourG) {
        return false;
    }
    if (m_SnowFlakeColourB != other->m_SnowFlakeColourB) {
        return false;
    }
    if (m_SnowFluffColourA != other->m_SnowFluffColourA) {
        return false;
    }
    if (m_SnowFluffColourR != other->m_SnowFluffColourR) {
        return false;
    }
    if (m_SnowFluffColourG != other->m_SnowFluffColourG) {
        return false;
    }
    if (m_SnowFluffColourB != other->m_SnowFluffColourB) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__20tWPInGameData_DangerPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Danger::isEqual(const tWPData* rhs)
{
    const tWPData_Danger* other = static_cast<const tWPData_Danger*>(rhs);
    if (m_Level != other->m_Level) {
        return false;
    }
    if (m_PointRate != other->m_PointRate) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__26tWPInGameData_MusicTrigger);
#ifdef SKIP_ASM
void tWPInGameData_MusicTrigger::setDefaults()
{
    m_Type = -1;
    m_Value = -1;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__17tWPInGameData_Mix);
#ifdef SKIP_ASM
void tWPInGameData_Mix::setDefaults()
{
    m_MixPreset = -1;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__22tWPInGameData_Ambience);
#ifdef SKIP_ASM
void tWPInGameData_Ambience::setDefaults()
{
    m_BankID = -1;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__20tWPInGameData_Speech);
#ifdef SKIP_ASM
void tWPInGameData_Speech::setDefaults()
{
    m_SpeechID = -1;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__20tWPInGameData_Camera);
#ifdef SKIP_ASM
void tWPInGameData_Camera::setDefaults()
{
    m_DrawDistance = 30000.0f;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__17tWPInGameData_Fog);
#ifdef SKIP_ASM
void tWPInGameData_Fog::setDefaults()
{
    m_FogDensity = 0.0f;
    m_FogNear = 3000.0f;
    m_FogFar = 30000.0f;
    m_FogColourR = 0.43f;
    m_FogColourG = 0.55f;
    m_FogColourB = 0.71f;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__23tWPInGameData_LightGlow);
#ifdef SKIP_ASM
void tWPInGameData_LightGlow::setDefaults()
{
    m_LightGlowCutoff = 1.0f;
    m_LightGlowCutoffScale = 1.0f;
    m_LightGlowCopyIntensity = 1.0f;
    m_LightGlowSourceIntensity = 1.0f;
    m_LightGlowFrameIntensity = 1.0f;
    m_LightGlowBlend2 = 0.0f;
    m_LightGlowBlend3 = 0.0f;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__24tWPInGameData_ScreenTint);
#ifdef SKIP_ASM
void tWPInGameData_ScreenTint::setDefaults()
{
    m_ScreenTintScaleR = 1.0f;
    m_ScreenTintScaleG = 1.0f;
    m_ScreenTintScaleB = 1.0f;
    m_ScreenTintOffsetR = 0.0f;
    m_ScreenTintOffsetG = 0.0f;
    m_ScreenTintOffsetB = 0.0f;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__20tWPInGameData_SkyBox);
#ifdef SKIP_ASM
void tWPInGameData_SkyBox::setDefaults()
{
    m_SkyBoxRotation = 0.0f;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__17tWPInGameData_Sun);
#ifdef SKIP_ASM
void tWPInGameData_Sun::setDefaults()
{
    m_SunPitchOffset = 0.0f;
    m_SunYawOffset = 0.0f;
    m_SunColorR = 1.0f;
    m_SunColorG = 1.0f;
    m_SunColorB = 1.0f;
    m_SunIntensity = 1.0f;
    m_SunType = 0;
    m_LensIntensity = 1.0f;
    m_SunRadius = 1.0f;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__21tWPInGameData_Surface);
#ifdef SKIP_ASM
void tWPInGameData_Surface::setDefaults()
{
    m_SnowSparkleDensity = 1.0f;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__22tWPInGameData_Lighting);
#ifdef SKIP_ASM
void tWPInGameData_Lighting::setDefaults()
{
    m_LightIrradianceName = kNullNameField;
    m_ShadowIrradianceName = kNullNameField;
    m_TunnelIrradianceName = kNullNameField;
    m_ObjectIrradianceName = kNullNameField;
    m_AmbientLightIntensityOffset = 1.0f;
    m_RimLightIntensityOffset = 0.75f;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__21tWPInGameData_Weather);
#ifdef SKIP_ASM
void tWPInGameData_Weather::setDefaults()
{
    m_SnowIntensity = 0.0f;
    m_FlakeSize = 6.0f;
    m_WindIntensity = 0.0f;
    m_WindRotation = 0.0f;
    m_PlayerWindIntensity = 0.0f;
    m_Temperature = 10.0f;
    m_SnowFlurries = 1.0f;
    m_SnowGravityMultiplier = 1.0f;
    m_SnowFluffItensity = 0.0f;
    m_SnowFluffWindIntensity = 0.0f;
    m_LightningChance = 0.0f;
    m_SnowFlakeColourA = 1.0f;
    m_SnowFlakeColourR = 1.0f;
    m_SnowFlakeColourG = 1.0f;
    m_SnowFlakeColourB = 1.0f;
    m_SnowFluffColourA = 0.06f;
    m_SnowFluffColourR = 1.0f;
    m_SnowFluffColourG = 1.0f;
    m_SnowFluffColourB = 1.0f;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", setDefaults__20tWPInGameData_Danger);
#ifdef SKIP_ASM
void tWPInGameData_Danger::setDefaults()
{
    m_Level = 0;
    m_PointRate = 0.0f;
    m_wpTravelDistance = 0.0f;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__26tWPInGameData_MusicTriggerP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_MusicTrigger::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_Type), sizeof(m_Type));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_Value), sizeof(m_Value));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__17tWPInGameData_MixP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Mix::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_MixPreset), sizeof(m_MixPreset));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__22tWPInGameData_AmbienceP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Ambience::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_BankID), sizeof(m_BankID));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__20tWPInGameData_SpeechP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Speech::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_SpeechID), sizeof(m_SpeechID));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__20tWPInGameData_CameraP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Camera::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_DrawDistance), sizeof(m_DrawDistance));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__17tWPInGameData_FogP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Fog::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_FogDensity), sizeof(m_FogDensity));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_FogNear), sizeof(m_FogNear));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_FogFar), sizeof(m_FogFar));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_FogColourR), sizeof(m_FogColourR));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_FogColourG), sizeof(m_FogColourG));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_FogColourB), sizeof(m_FogColourB));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__23tWPInGameData_LightGlowP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_LightGlow::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_LightGlowCutoff), sizeof(m_LightGlowCutoff));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_LightGlowCutoffScale), sizeof(m_LightGlowCutoffScale));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_LightGlowCopyIntensity), sizeof(m_LightGlowCopyIntensity));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_LightGlowSourceIntensity), sizeof(m_LightGlowSourceIntensity));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_LightGlowFrameIntensity), sizeof(m_LightGlowFrameIntensity));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_LightGlowBlend2), sizeof(m_LightGlowBlend2));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_LightGlowBlend3), sizeof(m_LightGlowBlend3));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__24tWPInGameData_ScreenTintP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_ScreenTint::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_ScreenTintScaleR), sizeof(m_ScreenTintScaleR));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_ScreenTintScaleG), sizeof(m_ScreenTintScaleG));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_ScreenTintScaleB), sizeof(m_ScreenTintScaleB));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_ScreenTintOffsetR), sizeof(m_ScreenTintOffsetR));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_ScreenTintOffsetG), sizeof(m_ScreenTintOffsetG));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_ScreenTintOffsetB), sizeof(m_ScreenTintOffsetB));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__20tWPInGameData_SkyBoxP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_SkyBox::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_SkyBoxRotation), sizeof(m_SkyBoxRotation));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__17tWPInGameData_SunP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Sun::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_SunPitchOffset), sizeof(m_SunPitchOffset));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SunYawOffset), sizeof(m_SunYawOffset));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SunColorR), sizeof(m_SunColorR));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SunColorG), sizeof(m_SunColorG));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SunColorB), sizeof(m_SunColorB));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SunIntensity), sizeof(m_SunIntensity));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SunType), sizeof(m_SunType));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_LensIntensity), sizeof(m_LensIntensity));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SunRadius), sizeof(m_SunRadius));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__21tWPInGameData_SurfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Surface::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_SnowSparkleDensity), sizeof(m_SnowSparkleDensity));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__22tWPInGameData_LightingP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Lighting::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_LightIrradianceName), sizeof(m_LightIrradianceName));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_ShadowIrradianceName), sizeof(m_ShadowIrradianceName));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_TunnelIrradianceName), sizeof(m_TunnelIrradianceName));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_ObjectIrradianceName), sizeof(m_ObjectIrradianceName));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_AmbientLightIntensityOffset), sizeof(m_AmbientLightIntensityOffset));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_RimLightIntensityOffset), sizeof(m_RimLightIntensityOffset));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__21tWPInGameData_WeatherP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Weather::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_SnowIntensity), sizeof(m_SnowIntensity));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_FlakeSize), sizeof(m_FlakeSize));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_WindIntensity), sizeof(m_WindIntensity));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_WindRotation), sizeof(m_WindRotation));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_PlayerWindIntensity), sizeof(m_PlayerWindIntensity));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_Temperature), sizeof(m_Temperature));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SnowFlurries), sizeof(m_SnowFlurries));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SnowGravityMultiplier), sizeof(m_SnowGravityMultiplier));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SnowFluffItensity), sizeof(m_SnowFluffItensity));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SnowFluffWindIntensity), sizeof(m_SnowFluffWindIntensity));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_LightningChance), sizeof(m_LightningChance));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SnowFlakeColourA), sizeof(m_SnowFlakeColourA));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SnowFlakeColourR), sizeof(m_SnowFlakeColourR));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SnowFlakeColourG), sizeof(m_SnowFlakeColourG));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SnowFlakeColourB), sizeof(m_SnowFlakeColourB));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SnowFluffColourA), sizeof(m_SnowFluffColourA));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SnowFluffColourR), sizeof(m_SnowFluffColourR));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SnowFluffColourG), sizeof(m_SnowFluffColourG));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_SnowFluffColourB), sizeof(m_SnowFluffColourB));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__20tWPInGameData_DangerP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Danger::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_Level), sizeof(m_Level));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->read(reinterpret_cast<char*>(&m_PointRate), sizeof(m_PointRate));
    data->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C26tWPInGameData_MusicTriggerP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_MusicTrigger::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_Type), sizeof(m_Type));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_Value), sizeof(m_Value));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C17tWPInGameData_MixP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Mix::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_MixPreset), sizeof(m_MixPreset));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C22tWPInGameData_AmbienceP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Ambience::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_BankID), sizeof(m_BankID));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C20tWPInGameData_SpeechP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Speech::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_SpeechID), sizeof(m_SpeechID));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C20tWPInGameData_CameraP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Camera::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_DrawDistance), sizeof(m_DrawDistance));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C17tWPInGameData_FogP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Fog::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_FogDensity), sizeof(m_FogDensity));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_FogNear), sizeof(m_FogNear));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_FogFar), sizeof(m_FogFar));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_FogColourR), sizeof(m_FogColourR));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_FogColourG), sizeof(m_FogColourG));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_FogColourB), sizeof(m_FogColourB));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C23tWPInGameData_LightGlowP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_LightGlow::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_LightGlowCutoff), sizeof(m_LightGlowCutoff));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_LightGlowCutoffScale), sizeof(m_LightGlowCutoffScale));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_LightGlowCopyIntensity), sizeof(m_LightGlowCopyIntensity));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_LightGlowSourceIntensity), sizeof(m_LightGlowSourceIntensity));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_LightGlowFrameIntensity), sizeof(m_LightGlowFrameIntensity));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_LightGlowBlend2), sizeof(m_LightGlowBlend2));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_LightGlowBlend3), sizeof(m_LightGlowBlend3));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C24tWPInGameData_ScreenTintP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_ScreenTint::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_ScreenTintScaleR), sizeof(m_ScreenTintScaleR));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_ScreenTintScaleG), sizeof(m_ScreenTintScaleG));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_ScreenTintScaleB), sizeof(m_ScreenTintScaleB));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_ScreenTintOffsetR), sizeof(m_ScreenTintOffsetR));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_ScreenTintOffsetG), sizeof(m_ScreenTintOffsetG));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_ScreenTintOffsetB), sizeof(m_ScreenTintOffsetB));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C20tWPInGameData_SkyBoxP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_SkyBox::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_SkyBoxRotation), sizeof(m_SkyBoxRotation));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C17tWPInGameData_SunP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Sun::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_SunPitchOffset), sizeof(m_SunPitchOffset));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SunYawOffset), sizeof(m_SunYawOffset));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SunColorR), sizeof(m_SunColorR));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SunColorG), sizeof(m_SunColorG));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SunColorB), sizeof(m_SunColorB));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SunIntensity), sizeof(m_SunIntensity));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SunType), sizeof(m_SunType));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_LensIntensity), sizeof(m_LensIntensity));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SunRadius), sizeof(m_SunRadius));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C21tWPInGameData_SurfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Surface::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_SnowSparkleDensity), sizeof(m_SnowSparkleDensity));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C22tWPInGameData_LightingP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Lighting::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_LightIrradianceName), sizeof(m_LightIrradianceName));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_ShadowIrradianceName), sizeof(m_ShadowIrradianceName));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_TunnelIrradianceName), sizeof(m_TunnelIrradianceName));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_ObjectIrradianceName), sizeof(m_ObjectIrradianceName));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_AmbientLightIntensityOffset), sizeof(m_AmbientLightIntensityOffset));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_RimLightIntensityOffset), sizeof(m_RimLightIntensityOffset));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C21tWPInGameData_WeatherP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Weather::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_SnowIntensity), sizeof(m_SnowIntensity));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_FlakeSize), sizeof(m_FlakeSize));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_WindIntensity), sizeof(m_WindIntensity));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_WindRotation), sizeof(m_WindRotation));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_PlayerWindIntensity), sizeof(m_PlayerWindIntensity));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_Temperature), sizeof(m_Temperature));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SnowFlurries), sizeof(m_SnowFlurries));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SnowGravityMultiplier), sizeof(m_SnowGravityMultiplier));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SnowFluffItensity), sizeof(m_SnowFluffItensity));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SnowFluffWindIntensity), sizeof(m_SnowFluffWindIntensity));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_LightningChance), sizeof(m_LightningChance));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SnowFlakeColourA), sizeof(m_SnowFlakeColourA));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SnowFlakeColourR), sizeof(m_SnowFlakeColourR));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SnowFlakeColourG), sizeof(m_SnowFlakeColourG));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SnowFlakeColourB), sizeof(m_SnowFlakeColourB));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SnowFluffColourA), sizeof(m_SnowFluffColourA));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SnowFluffColourR), sizeof(m_SnowFluffColourR));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SnowFluffColourG), sizeof(m_SnowFluffColourG));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_SnowFluffColourB), sizeof(m_SnowFluffColourB));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C20tWPInGameData_DangerP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Danger::writeToReplayFrame(cReplayFramePtr* data) const
{
    data->write(reinterpret_cast<const char*>(&m_Level), sizeof(m_Level));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    data->write(reinterpret_cast<const char*>(&m_PointRate), sizeof(m_PointRate));
    data->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", reset__18cWorldPainterQuery);
#ifdef SKIP_ASM
// Marks every query as having no result yet.
void cWorldPainterQuery::reset()
{
    for (cWorldPainterQuery* query = m_queryListStart; query; query = query->m_next) {
        query->m_data->m_wpTravelDistance = -99999.0f;
    }
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", reset__16cWorldPainterMan);
#ifdef SKIP_ASM
void cWorldPainterMan::reset()
{
    cWorldPainterQuery::reset();
}
#endif

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483CB8);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483CD0);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483CE0);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483CF0);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483D00);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483D10);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483D20);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483D38);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483D50);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483D60);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483D70);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483D80);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483D90);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483DA0);

INCLUDE_ASM("worldpainter/worldpainterquery", __18cWorldPainterQueryG23tWorldPainterRegionType);
#ifdef SKIP_ASM
// Creates the result block for the queried layer and puts the query on the list.
cWorldPainterQuery::cWorldPainterQuery(tWorldPainterRegionType regiontype)
{
    m_regionType.m_layer = regiontype.m_layer;
    m_regionType.m_id = regiontype.m_id;
    // 0xFF800000 (the bit pattern of -infinity) converted as an integer value: 4286578688.0f.
    m_x = 0xFF800000u;
    m_y = 0xFF800000u;
    switch (m_regionType.m_id) {
    case 0:
        m_data = new ("tWPIGD_MusicTrigger", 0, 0) tWPInGameData_MusicTrigger;
        break;
    case 1:
        m_data = new ("tWPIGD_Mix", 0, 0) tWPInGameData_Mix;
        break;
    case 2:
        m_data = new ("tWPIGD_Ambience", 0, 0) tWPInGameData_Ambience;
        break;
    case 3:
        m_data = new ("tWPIGD_Speech", 0, 0) tWPInGameData_Speech;
        break;
    case 4:
        m_data = new ("tWPIGD_Camera", 0, 0) tWPInGameData_Camera;
        break;
    case 5:
        m_data = new ("tWPIGD_Fog", 0, 0) tWPInGameData_Fog;
        break;
    case 6:
        m_data = new ("tWPIGD_LightGlow", 0, 0) tWPInGameData_LightGlow;
        break;
    case 7:
        m_data = new ("tWPIGD_ScreenTint", 0, 0) tWPInGameData_ScreenTint;
        break;
    case 8:
        m_data = new ("tWPIGD_SkyBox", 0, 0) tWPInGameData_SkyBox;
        break;
    case 9:
        m_data = new ("tWPIGD_Sun", 0, 0) tWPInGameData_Sun;
        break;
    case 10:
        m_data = new ("tWPIGD_Surface", 0, 0) tWPInGameData_Surface;
        break;
    case 11:
        m_data = new ("tWPIGD_Lighting", 0, 0) tWPInGameData_Lighting;
        break;
    case 12:
        m_data = new ("tWPIGD_Weather", 0, 0) tWPInGameData_Weather;
        break;
    case 13:
        m_data = new ("tWPIGD_Danger", 0, 0) tWPInGameData_Danger;
        break;
    }
    m_next = m_queryListStart;
    m_queryListStart = this;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", _$_18cWorldPainterQuery);
#ifdef SKIP_ASM
// Frees the result and takes the query out of the list.
cWorldPainterQuery::~cWorldPainterQuery()
{
    delete m_data;
    cWorldPainterQuery* query = m_queryListStart;
    if (query == this) {
        m_queryListStart = m_next;
    } else {
        while (query->m_next != this) {
            query = query->m_next;
        }
        if (query) {
            query->m_next = m_next;
        }
    }
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", queryPosition__18cWorldPainterQueryfff);
#ifdef SKIP_ASM
// Moves the query to a position and returns its values there: they are blended towards the painted region's data
// by the distance travelled since the last query, and set to the defaults where nothing is painted.
tWPInGameData* cWorldPainterQuery::queryPosition(float fx, float fy, float blend)
{
    cWorldPainterMan* man = SSXApp->getGame()->getWorld()->m_pWorldPainterMan;
    bool first = m_data->m_wpTravelDistance == -99999.0f;
    if (!first) {
        float dx = m_x - fx;
        float dy = m_y - fy;
        m_data->m_wpTravelDistance += EA::Math::fSqrt(dx * dx + dy * dy);
    }
    unsigned int section = cWorldPainterMan::getCurrSection();
    m_x = fx;
    m_y = fy;
    while (man->hasLayerData(section)) {
        cWorldPainterLayer* layer = man->getWPSection(section)->getWPLayer(m_regionType.m_layer);
        if (!layer) {
            if (first) {
                m_data->setDefaults();
            }
            break;
        }
        tWPRegion* region = lookupRegion(layer, m_x, m_y);
        if (!region) {
            break;
        }
        if (region->m_iRegionType == m_regionType.m_id) {
            if (m_data->isEqual(region->getData())) {
                m_data->m_wpTravelDistance = 0.0f;
            }
            if (first) {
                m_data->blend(region->getData(), -1.0f);
                m_data->m_wpTravelDistance = 0.0f;
            } else if (blend == -99999.0f) {
                blend = 0.0f;
                if (blend <= region->getData()->m_blendData && region->getData()->m_blendData <= m_data->m_wpTravelDistance) {
                    m_data->blend(region->getData(), 1.0f);
                    m_data->m_wpTravelDistance = blend;
                } else {
                    m_data->blend(region->getData(), -region->getData()->m_blendData);
                }
            } else {
                m_data->blend(region->getData(), blend);
            }
        }
        return m_data;
    }
    m_data->setDefaults();
    return m_data;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", lookupRegion__18cWorldPainterQueryP18cWorldPainterLayerff);
#ifdef SKIP_ASM
tWPRegion* cWorldPainterQuery::lookupRegion(cWorldPainterLayer* pWPLayer, float fx, float fy)
{
    int index = pWPLayer->getQuadTreeContents(fx, fy);
    if (index == -1) {
        return 0;
    }
    return pWPLayer->getRegion(index);
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", getQuery__16cWorldPainterManRC23tWorldPainterRegionType);
#ifdef SKIP_ASM
cWorldPainterQuery* cWorldPainterMan::getQuery(const tWorldPainterRegionType& type)
{
    return new ("WorldPainterQuery", 0, 0) cWorldPainterQuery(type);
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__13tWPInGameDataRiRCif);
#ifdef SKIP_ASM
void tWPInGameData::blend(int& value, const int& target, float blend)
{
    if (blend == 1.0f) {
        value = target;
    } else {
        value = value * (1.0f - blend) + target * blend;
    }
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", blend__13tWPInGameDataRfRCff);
#ifdef SKIP_ASM
void tWPInGameData::blend(float& value, const float& target, float blend)
{
    if (blend == 1.0f) {
        value = target;
    } else {
        value = value * (1.0f - blend) + target * blend;
    }
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", func_002C0B30__FPCce);
#ifdef SKIP_ASM
// A compiled-out debug print: it only spills its arguments and returns the format (as func_002718A8 does).
const char* func_002C0B30(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", func_002C0B70);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from cfm_sav.h's statics. Its symbol gets this name through
// config/static_inits.txt (scripts/rename_static_init.py).
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__13tWPInGameData);
#ifdef SKIP_ASM
// Empty (PSP name; retail's tWPInGameData vtable uses it).
void tWPInGameData::debugBlend() {}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", _$_18tWorldPainterQuery);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in visualfx/renderstateman.h (July 17: .gnu.linkonce.t._$_18tWorldPainterQuery).
#endif

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483DE8);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$18cWorldPainterQuery);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$20tWPInGameData_Danger);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$21tWPInGameData_Weather);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$22tWPInGameData_Lighting);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$21tWPInGameData_Surface);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$17tWPInGameData_Sun);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$20tWPInGameData_SkyBox);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$24tWPInGameData_ScreenTint);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$23tWPInGameData_LightGlow);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$17tWPInGameData_Fog);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$20tWPInGameData_Camera);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$20tWPInGameData_Speech);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$22tWPInGameData_Ambience);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$17tWPInGameData_Mix);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$26tWPInGameData_MusicTrigger);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$18tWorldPainterQuery);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$13tWPInGameData);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00485F88);

INCLUDE_ASM("worldpainter/worldpainterquery", Type__26tWPInGameData_MusicTrigger);
#ifdef SKIP_ASM
const int& tWPInGameData_MusicTrigger::Type()
{
    return m_Type;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", Value__26tWPInGameData_MusicTrigger);
#ifdef SKIP_ASM
const int& tWPInGameData_MusicTrigger::Value()
{
    return m_Value;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", MixPreset__17tWPInGameData_Mix);
#ifdef SKIP_ASM
const int& tWPInGameData_Mix::MixPreset()
{
    return m_MixPreset;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", BankID__22tWPInGameData_Ambience);
#ifdef SKIP_ASM
const int& tWPInGameData_Ambience::BankID()
{
    return m_BankID;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SpeechID__20tWPInGameData_Speech);
#ifdef SKIP_ASM
const int& tWPInGameData_Speech::SpeechID()
{
    return m_SpeechID;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", DrawDistance__20tWPInGameData_Camera);
#ifdef SKIP_ASM
const float& tWPInGameData_Camera::DrawDistance()
{
    return m_DrawDistance;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FogDensity__17tWPInGameData_Fog);
#ifdef SKIP_ASM
const float& tWPInGameData_Fog::FogDensity()
{
    return m_FogDensity;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FogNear__17tWPInGameData_Fog);
#ifdef SKIP_ASM
const float& tWPInGameData_Fog::FogNear()
{
    return m_FogNear;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FogFar__17tWPInGameData_Fog);
#ifdef SKIP_ASM
const float& tWPInGameData_Fog::FogFar()
{
    return m_FogFar;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FogColourR__17tWPInGameData_Fog);
#ifdef SKIP_ASM
const float& tWPInGameData_Fog::FogColourR()
{
    return m_FogColourR;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FogColourG__17tWPInGameData_Fog);
#ifdef SKIP_ASM
const float& tWPInGameData_Fog::FogColourG()
{
    return m_FogColourG;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FogColourB__17tWPInGameData_Fog);
#ifdef SKIP_ASM
const float& tWPInGameData_Fog::FogColourB()
{
    return m_FogColourB;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowCutoff__23tWPInGameData_LightGlow);
#ifdef SKIP_ASM
const float& tWPInGameData_LightGlow::LightGlowCutoff()
{
    return m_LightGlowCutoff;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowCutoffScale__23tWPInGameData_LightGlow);
#ifdef SKIP_ASM
const float& tWPInGameData_LightGlow::LightGlowCutoffScale()
{
    return m_LightGlowCutoffScale;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowCopyIntensity__23tWPInGameData_LightGlow);
#ifdef SKIP_ASM
const float& tWPInGameData_LightGlow::LightGlowCopyIntensity()
{
    return m_LightGlowCopyIntensity;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowSourceIntensity__23tWPInGameData_LightGlow);
#ifdef SKIP_ASM
const float& tWPInGameData_LightGlow::LightGlowSourceIntensity()
{
    return m_LightGlowSourceIntensity;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowFrameIntensity__23tWPInGameData_LightGlow);
#ifdef SKIP_ASM
const float& tWPInGameData_LightGlow::LightGlowFrameIntensity()
{
    return m_LightGlowFrameIntensity;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowBlend2__23tWPInGameData_LightGlow);
#ifdef SKIP_ASM
const float& tWPInGameData_LightGlow::LightGlowBlend2()
{
    return m_LightGlowBlend2;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightGlowBlend3__23tWPInGameData_LightGlow);
#ifdef SKIP_ASM
const float& tWPInGameData_LightGlow::LightGlowBlend3()
{
    return m_LightGlowBlend3;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ScreenTintScaleR__24tWPInGameData_ScreenTint);
#ifdef SKIP_ASM
const float& tWPInGameData_ScreenTint::ScreenTintScaleR()
{
    return m_ScreenTintScaleR;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ScreenTintScaleG__24tWPInGameData_ScreenTint);
#ifdef SKIP_ASM
const float& tWPInGameData_ScreenTint::ScreenTintScaleG()
{
    return m_ScreenTintScaleG;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ScreenTintScaleB__24tWPInGameData_ScreenTint);
#ifdef SKIP_ASM
const float& tWPInGameData_ScreenTint::ScreenTintScaleB()
{
    return m_ScreenTintScaleB;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ScreenTintOffsetR__24tWPInGameData_ScreenTint);
#ifdef SKIP_ASM
const float& tWPInGameData_ScreenTint::ScreenTintOffsetR()
{
    return m_ScreenTintOffsetR;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ScreenTintOffsetG__24tWPInGameData_ScreenTint);
#ifdef SKIP_ASM
const float& tWPInGameData_ScreenTint::ScreenTintOffsetG()
{
    return m_ScreenTintOffsetG;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ScreenTintOffsetB__24tWPInGameData_ScreenTint);
#ifdef SKIP_ASM
const float& tWPInGameData_ScreenTint::ScreenTintOffsetB()
{
    return m_ScreenTintOffsetB;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SkyBoxRotation__20tWPInGameData_SkyBox);
#ifdef SKIP_ASM
const float& tWPInGameData_SkyBox::SkyBoxRotation()
{
    return m_SkyBoxRotation;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunPitchOffset__17tWPInGameData_Sun);
#ifdef SKIP_ASM
const float& tWPInGameData_Sun::SunPitchOffset()
{
    return m_SunPitchOffset;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunYawOffset__17tWPInGameData_Sun);
#ifdef SKIP_ASM
const float& tWPInGameData_Sun::SunYawOffset()
{
    return m_SunYawOffset;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunColorR__17tWPInGameData_Sun);
#ifdef SKIP_ASM
const float& tWPInGameData_Sun::SunColorR()
{
    return m_SunColorR;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunColorG__17tWPInGameData_Sun);
#ifdef SKIP_ASM
const float& tWPInGameData_Sun::SunColorG()
{
    return m_SunColorG;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunColorB__17tWPInGameData_Sun);
#ifdef SKIP_ASM
const float& tWPInGameData_Sun::SunColorB()
{
    return m_SunColorB;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunIntensity__17tWPInGameData_Sun);
#ifdef SKIP_ASM
const float& tWPInGameData_Sun::SunIntensity()
{
    return m_SunIntensity;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunType__17tWPInGameData_Sun);
#ifdef SKIP_ASM
const int& tWPInGameData_Sun::SunType()
{
    return m_SunType;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LensIntensity__17tWPInGameData_Sun);
#ifdef SKIP_ASM
const float& tWPInGameData_Sun::LensIntensity()
{
    return m_LensIntensity;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SunRadius__17tWPInGameData_Sun);
#ifdef SKIP_ASM
const float& tWPInGameData_Sun::SunRadius()
{
    return m_SunRadius;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowSparkleDensity__21tWPInGameData_Surface);
#ifdef SKIP_ASM
const float& tWPInGameData_Surface::SnowSparkleDensity()
{
    return m_SnowSparkleDensity;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightIrradianceName__22tWPInGameData_Lighting);
#ifdef SKIP_ASM
const tWPNameField& tWPInGameData_Lighting::LightIrradianceName()
{
    return m_LightIrradianceName;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ShadowIrradianceName__22tWPInGameData_Lighting);
#ifdef SKIP_ASM
const tWPNameField& tWPInGameData_Lighting::ShadowIrradianceName()
{
    return m_ShadowIrradianceName;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", TunnelIrradianceName__22tWPInGameData_Lighting);
#ifdef SKIP_ASM
const tWPNameField& tWPInGameData_Lighting::TunnelIrradianceName()
{
    return m_TunnelIrradianceName;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", ObjectIrradianceName__22tWPInGameData_Lighting);
#ifdef SKIP_ASM
const tWPNameField& tWPInGameData_Lighting::ObjectIrradianceName()
{
    return m_ObjectIrradianceName;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", AmbientLightIntensityOffset__22tWPInGameData_Lighting);
#ifdef SKIP_ASM
const float& tWPInGameData_Lighting::AmbientLightIntensityOffset()
{
    return m_AmbientLightIntensityOffset;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", RimLightIntensityOffset__22tWPInGameData_Lighting);
#ifdef SKIP_ASM
const float& tWPInGameData_Lighting::RimLightIntensityOffset()
{
    return m_RimLightIntensityOffset;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowIntensity__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowIntensity()
{
    return m_SnowIntensity;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", FlakeSize__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::FlakeSize()
{
    return m_FlakeSize;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", WindIntensity__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::WindIntensity()
{
    return m_WindIntensity;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", WindRotation__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::WindRotation()
{
    return m_WindRotation;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", PlayerWindIntensity__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::PlayerWindIntensity()
{
    return m_PlayerWindIntensity;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", Temperature__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::Temperature()
{
    return m_Temperature;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFlurries__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowFlurries()
{
    return m_SnowFlurries;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowGravityMultiplier__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowGravityMultiplier()
{
    return m_SnowGravityMultiplier;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFluffItensity__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowFluffItensity()
{
    return m_SnowFluffItensity;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFluffWindIntensity__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowFluffWindIntensity()
{
    return m_SnowFluffWindIntensity;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", LightningChance__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::LightningChance()
{
    return m_LightningChance;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFlakeColourA__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowFlakeColourA()
{
    return m_SnowFlakeColourA;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFlakeColourR__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowFlakeColourR()
{
    return m_SnowFlakeColourR;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFlakeColourG__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowFlakeColourG()
{
    return m_SnowFlakeColourG;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFlakeColourB__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowFlakeColourB()
{
    return m_SnowFlakeColourB;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFluffColourA__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowFluffColourA()
{
    return m_SnowFluffColourA;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFluffColourR__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowFluffColourR()
{
    return m_SnowFluffColourR;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFluffColourG__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowFluffColourG()
{
    return m_SnowFluffColourG;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", SnowFluffColourB__21tWPInGameData_Weather);
#ifdef SKIP_ASM
const float& tWPInGameData_Weather::SnowFluffColourB()
{
    return m_SnowFluffColourB;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", Level__20tWPInGameData_Danger);
#ifdef SKIP_ASM
const int& tWPInGameData_Danger::Level()
{
    return m_Level;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", PointRate__20tWPInGameData_Danger);
#ifdef SKIP_ASM
const float& tWPInGameData_Danger::PointRate()
{
    return m_PointRate;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", func_002C1688);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif
