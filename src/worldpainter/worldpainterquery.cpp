#include "common.h"
#include "worldpainter/wpingamedata.h"
#include "replay/frameptr.h"
#include "worldpainter/worldpainterquery.h"
#include "worldpainter/worldpainterman.h"
#include "bx/memman.h"
#include "worldpainter/worldpainterman.h"
#include "worldpainter/worldpainterquery.h"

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

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BCC00);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BCCC8);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BCD68);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BCE08);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BCEA8);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BCF38);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BD068);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BD1B8);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BD2E8);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BD378);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BD518);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BD5A8);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BD698);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002BD968);

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__26tWPInGameData_MusicTrigger);
#ifdef SKIP_ASM
void tWPInGameData_MusicTrigger::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__17tWPInGameData_Mix);
#ifdef SKIP_ASM
void tWPInGameData_Mix::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__22tWPInGameData_Ambience);
#ifdef SKIP_ASM
void tWPInGameData_Ambience::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__20tWPInGameData_Speech);
#ifdef SKIP_ASM
void tWPInGameData_Speech::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__20tWPInGameData_Camera);
#ifdef SKIP_ASM
void tWPInGameData_Camera::debugBlend()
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

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__22tWPInGameData_Lighting);
#ifdef SKIP_ASM
void tWPInGameData_Lighting::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__21tWPInGameData_Weather);
#ifdef SKIP_ASM
void tWPInGameData_Weather::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", debugBlend__20tWPInGameData_Danger);
#ifdef SKIP_ASM
void tWPInGameData_Danger::debugBlend()
{
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__26tWPInGameData_MusicTriggerPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_MusicTrigger::isEqual(const tWPData* data)
{
    const tWPData_MusicTrigger* other = static_cast<const tWPData_MusicTrigger*>(data);
    if (m_Type != other->m_Type) {
        return false;
    }
    return m_Value == other->m_Value;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__17tWPInGameData_MixPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Mix::isEqual(const tWPData* data)
{
    const tWPData_Mix* other = static_cast<const tWPData_Mix*>(data);
    return m_MixPreset == other->m_MixPreset;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__22tWPInGameData_AmbiencePC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Ambience::isEqual(const tWPData* data)
{
    const tWPData_Ambience* other = static_cast<const tWPData_Ambience*>(data);
    return m_BankID == other->m_BankID;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__20tWPInGameData_SpeechPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Speech::isEqual(const tWPData* data)
{
    const tWPData_Speech* other = static_cast<const tWPData_Speech*>(data);
    return m_SpeechID == other->m_SpeechID;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__20tWPInGameData_CameraPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Camera::isEqual(const tWPData* data)
{
    const tWPData_Camera* other = static_cast<const tWPData_Camera*>(data);
    if (m_DrawDistance != other->m_DrawDistance) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__17tWPInGameData_FogPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Fog::isEqual(const tWPData* data)
{
    const tWPData_Fog* other = static_cast<const tWPData_Fog*>(data);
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
bool tWPInGameData_LightGlow::isEqual(const tWPData* data)
{
    const tWPData_LightGlow* other = static_cast<const tWPData_LightGlow*>(data);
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
bool tWPInGameData_ScreenTint::isEqual(const tWPData* data)
{
    const tWPData_ScreenTint* other = static_cast<const tWPData_ScreenTint*>(data);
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
bool tWPInGameData_SkyBox::isEqual(const tWPData* data)
{
    const tWPData_SkyBox* other = static_cast<const tWPData_SkyBox*>(data);
    if (m_SkyBoxRotation != other->m_SkyBoxRotation) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__17tWPInGameData_SunPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Sun::isEqual(const tWPData* data)
{
    const tWPData_Sun* other = static_cast<const tWPData_Sun*>(data);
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
bool tWPInGameData_Surface::isEqual(const tWPData* data)
{
    const tWPData_Surface* other = static_cast<const tWPData_Surface*>(data);
    if (m_SnowSparkleDensity != other->m_SnowSparkleDensity) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", isEqual__22tWPInGameData_LightingPC7tWPData);
#ifdef SKIP_ASM
bool tWPInGameData_Lighting::isEqual(const tWPData* data)
{
    const tWPData_Lighting* other = static_cast<const tWPData_Lighting*>(data);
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
bool tWPInGameData_Weather::isEqual(const tWPData* data)
{
    const tWPData_Weather* other = static_cast<const tWPData_Weather*>(data);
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
bool tWPInGameData_Danger::isEqual(const tWPData* data)
{
    const tWPData_Danger* other = static_cast<const tWPData_Danger*>(data);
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
    m_LightIrradianceName = D_004A53D0;
    m_ShadowIrradianceName = D_004A53D0;
    m_TunnelIrradianceName = D_004A53D0;
    m_ObjectIrradianceName = D_004A53D0;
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
void tWPInGameData_MusicTrigger::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_Type), sizeof(m_Type));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_Value), sizeof(m_Value));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__17tWPInGameData_MixP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Mix::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_MixPreset), sizeof(m_MixPreset));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__22tWPInGameData_AmbienceP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Ambience::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_BankID), sizeof(m_BankID));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__20tWPInGameData_SpeechP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Speech::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_SpeechID), sizeof(m_SpeechID));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__20tWPInGameData_CameraP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Camera::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_DrawDistance), sizeof(m_DrawDistance));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__17tWPInGameData_FogP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Fog::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_FogDensity), sizeof(m_FogDensity));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_FogNear), sizeof(m_FogNear));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_FogFar), sizeof(m_FogFar));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_FogColourR), sizeof(m_FogColourR));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_FogColourG), sizeof(m_FogColourG));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_FogColourB), sizeof(m_FogColourB));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__23tWPInGameData_LightGlowP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_LightGlow::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_LightGlowCutoff), sizeof(m_LightGlowCutoff));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_LightGlowCutoffScale), sizeof(m_LightGlowCutoffScale));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_LightGlowCopyIntensity), sizeof(m_LightGlowCopyIntensity));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_LightGlowSourceIntensity), sizeof(m_LightGlowSourceIntensity));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_LightGlowFrameIntensity), sizeof(m_LightGlowFrameIntensity));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_LightGlowBlend2), sizeof(m_LightGlowBlend2));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_LightGlowBlend3), sizeof(m_LightGlowBlend3));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__24tWPInGameData_ScreenTintP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_ScreenTint::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_ScreenTintScaleR), sizeof(m_ScreenTintScaleR));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_ScreenTintScaleG), sizeof(m_ScreenTintScaleG));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_ScreenTintScaleB), sizeof(m_ScreenTintScaleB));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_ScreenTintOffsetR), sizeof(m_ScreenTintOffsetR));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_ScreenTintOffsetG), sizeof(m_ScreenTintOffsetG));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_ScreenTintOffsetB), sizeof(m_ScreenTintOffsetB));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__20tWPInGameData_SkyBoxP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_SkyBox::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_SkyBoxRotation), sizeof(m_SkyBoxRotation));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__17tWPInGameData_SunP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Sun::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_SunPitchOffset), sizeof(m_SunPitchOffset));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SunYawOffset), sizeof(m_SunYawOffset));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SunColorR), sizeof(m_SunColorR));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SunColorG), sizeof(m_SunColorG));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SunColorB), sizeof(m_SunColorB));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SunIntensity), sizeof(m_SunIntensity));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SunType), sizeof(m_SunType));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_LensIntensity), sizeof(m_LensIntensity));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SunRadius), sizeof(m_SunRadius));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__21tWPInGameData_SurfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Surface::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_SnowSparkleDensity), sizeof(m_SnowSparkleDensity));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__22tWPInGameData_LightingP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Lighting::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_LightIrradianceName), sizeof(m_LightIrradianceName));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_ShadowIrradianceName), sizeof(m_ShadowIrradianceName));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_TunnelIrradianceName), sizeof(m_TunnelIrradianceName));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_ObjectIrradianceName), sizeof(m_ObjectIrradianceName));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_AmbientLightIntensityOffset), sizeof(m_AmbientLightIntensityOffset));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_RimLightIntensityOffset), sizeof(m_RimLightIntensityOffset));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__21tWPInGameData_WeatherP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Weather::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_SnowIntensity), sizeof(m_SnowIntensity));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_FlakeSize), sizeof(m_FlakeSize));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_WindIntensity), sizeof(m_WindIntensity));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_WindRotation), sizeof(m_WindRotation));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_PlayerWindIntensity), sizeof(m_PlayerWindIntensity));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_Temperature), sizeof(m_Temperature));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SnowFlurries), sizeof(m_SnowFlurries));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SnowGravityMultiplier), sizeof(m_SnowGravityMultiplier));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SnowFluffItensity), sizeof(m_SnowFluffItensity));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SnowFluffWindIntensity), sizeof(m_SnowFluffWindIntensity));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_LightningChance), sizeof(m_LightningChance));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SnowFlakeColourA), sizeof(m_SnowFlakeColourA));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SnowFlakeColourR), sizeof(m_SnowFlakeColourR));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SnowFlakeColourG), sizeof(m_SnowFlakeColourG));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SnowFlakeColourB), sizeof(m_SnowFlakeColourB));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SnowFluffColourA), sizeof(m_SnowFluffColourA));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SnowFluffColourR), sizeof(m_SnowFluffColourR));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SnowFluffColourG), sizeof(m_SnowFluffColourG));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_SnowFluffColourB), sizeof(m_SnowFluffColourB));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", readFromReplayFrame__20tWPInGameData_DangerP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Danger::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&m_Level), sizeof(m_Level));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->read(reinterpret_cast<char*>(&m_PointRate), sizeof(m_PointRate));
    frame->read(reinterpret_cast<char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C26tWPInGameData_MusicTriggerP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_MusicTrigger::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_Type), sizeof(m_Type));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_Value), sizeof(m_Value));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C17tWPInGameData_MixP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Mix::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_MixPreset), sizeof(m_MixPreset));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C22tWPInGameData_AmbienceP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Ambience::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_BankID), sizeof(m_BankID));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C20tWPInGameData_SpeechP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Speech::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_SpeechID), sizeof(m_SpeechID));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C20tWPInGameData_CameraP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Camera::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_DrawDistance), sizeof(m_DrawDistance));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C17tWPInGameData_FogP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Fog::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_FogDensity), sizeof(m_FogDensity));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_FogNear), sizeof(m_FogNear));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_FogFar), sizeof(m_FogFar));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_FogColourR), sizeof(m_FogColourR));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_FogColourG), sizeof(m_FogColourG));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_FogColourB), sizeof(m_FogColourB));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C23tWPInGameData_LightGlowP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_LightGlow::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_LightGlowCutoff), sizeof(m_LightGlowCutoff));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_LightGlowCutoffScale), sizeof(m_LightGlowCutoffScale));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_LightGlowCopyIntensity), sizeof(m_LightGlowCopyIntensity));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_LightGlowSourceIntensity), sizeof(m_LightGlowSourceIntensity));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_LightGlowFrameIntensity), sizeof(m_LightGlowFrameIntensity));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_LightGlowBlend2), sizeof(m_LightGlowBlend2));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_LightGlowBlend3), sizeof(m_LightGlowBlend3));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C24tWPInGameData_ScreenTintP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_ScreenTint::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_ScreenTintScaleR), sizeof(m_ScreenTintScaleR));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_ScreenTintScaleG), sizeof(m_ScreenTintScaleG));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_ScreenTintScaleB), sizeof(m_ScreenTintScaleB));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_ScreenTintOffsetR), sizeof(m_ScreenTintOffsetR));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_ScreenTintOffsetG), sizeof(m_ScreenTintOffsetG));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_ScreenTintOffsetB), sizeof(m_ScreenTintOffsetB));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C20tWPInGameData_SkyBoxP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_SkyBox::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_SkyBoxRotation), sizeof(m_SkyBoxRotation));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C17tWPInGameData_SunP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Sun::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_SunPitchOffset), sizeof(m_SunPitchOffset));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SunYawOffset), sizeof(m_SunYawOffset));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SunColorR), sizeof(m_SunColorR));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SunColorG), sizeof(m_SunColorG));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SunColorB), sizeof(m_SunColorB));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SunIntensity), sizeof(m_SunIntensity));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SunType), sizeof(m_SunType));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_LensIntensity), sizeof(m_LensIntensity));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SunRadius), sizeof(m_SunRadius));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C21tWPInGameData_SurfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Surface::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_SnowSparkleDensity), sizeof(m_SnowSparkleDensity));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C22tWPInGameData_LightingP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Lighting::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_LightIrradianceName), sizeof(m_LightIrradianceName));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_ShadowIrradianceName), sizeof(m_ShadowIrradianceName));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_TunnelIrradianceName), sizeof(m_TunnelIrradianceName));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_ObjectIrradianceName), sizeof(m_ObjectIrradianceName));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_AmbientLightIntensityOffset), sizeof(m_AmbientLightIntensityOffset));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_RimLightIntensityOffset), sizeof(m_RimLightIntensityOffset));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C21tWPInGameData_WeatherP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Weather::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_SnowIntensity), sizeof(m_SnowIntensity));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_FlakeSize), sizeof(m_FlakeSize));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_WindIntensity), sizeof(m_WindIntensity));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_WindRotation), sizeof(m_WindRotation));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_PlayerWindIntensity), sizeof(m_PlayerWindIntensity));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_Temperature), sizeof(m_Temperature));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SnowFlurries), sizeof(m_SnowFlurries));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SnowGravityMultiplier), sizeof(m_SnowGravityMultiplier));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SnowFluffItensity), sizeof(m_SnowFluffItensity));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SnowFluffWindIntensity), sizeof(m_SnowFluffWindIntensity));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_LightningChance), sizeof(m_LightningChance));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SnowFlakeColourA), sizeof(m_SnowFlakeColourA));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SnowFlakeColourR), sizeof(m_SnowFlakeColourR));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SnowFlakeColourG), sizeof(m_SnowFlakeColourG));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SnowFlakeColourB), sizeof(m_SnowFlakeColourB));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SnowFluffColourA), sizeof(m_SnowFluffColourA));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SnowFluffColourR), sizeof(m_SnowFluffColourR));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SnowFluffColourG), sizeof(m_SnowFluffColourG));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_SnowFluffColourB), sizeof(m_SnowFluffColourB));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", writeToReplayFrame__C20tWPInGameData_DangerP15cReplayFramePtr);
#ifdef SKIP_ASM
void tWPInGameData_Danger::writeToReplayFrame(cReplayFramePtr* frame) const
{
    frame->write(reinterpret_cast<const char*>(&m_Level), sizeof(m_Level));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
    frame->write(reinterpret_cast<const char*>(&m_PointRate), sizeof(m_PointRate));
    frame->write(reinterpret_cast<const char*>(&m_wpTravelDistance), sizeof(m_wpTravelDistance));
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

INCLUDE_ASM("worldpainter/worldpainterquery", lookupRegion__18cWorldPainterQueryP18cWorldPainterLayerff);
#ifdef SKIP_ASM
tWPRegion* cWorldPainterQuery::lookupRegion(cWorldPainterLayer* layer, float x, float y)
{
    int index = layer->getQuadTreeContents(x, y);
    if (index == -1) {
        return 0;
    }
    return layer->getRegion(index);
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", getQuery__16cWorldPainterManRC23tWorldPainterRegionType);
#ifdef SKIP_ASM
cWorldPainterQuery* cWorldPainterMan::getQuery(const tWorldPainterRegionType& regionType)
{
    return new ("WorldPainterQuery", 0, 0) cWorldPainterQuery(regionType);
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", func_002C0AA0__13tWPInGameDataRiRCif);
#ifdef SKIP_ASM
void tWPInGameData::func_002C0AA0(int& value, const int& target, float blend)
{
    if (blend == 1.0f) {
        value = target;
    } else {
        value = value * (1.0f - blend) + target * blend;
    }
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", func_002C0AF0__13tWPInGameDataRfRCff);
#ifdef SKIP_ASM
void tWPInGameData::func_002C0AF0(float& value, const float& target, float blend)
{
    if (blend == 1.0f) {
        value = target;
    } else {
        value = value * (1.0f - blend) + target * blend;
    }
}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", func_002C0B30);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002C0B70);

INCLUDE_ASM("worldpainter/worldpainterquery", func_002C1458__Fv);
#ifdef SKIP_ASM
void func_002C1458() {}
#endif

INCLUDE_ASM("worldpainter/worldpainterquery", func_002C1460);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483DE8);

INCLUDE_RODATA("worldpainter/worldpainterquery", _vt$18cWorldPainterQuery);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00483E20);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00484058);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00484290);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_004844C8);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00484700);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00484938);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00484B70);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00484DA8);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00484FE0);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00485218);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00485450);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00485688);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_004858C0);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00485AF8);

INCLUDE_RODATA("worldpainter/worldpainterquery", D_00485D30);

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
