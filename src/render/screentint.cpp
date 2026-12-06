#include "common.h"
#include "render/screentint.h"

int cScreenTint::m_Enable = 1;
int cScreenTint::m_OverrideWP = 0;
int cScreenTint::m_DisplayValues = 1;
float cScreenTint::m_ColourR = 1.0f;
float cScreenTint::m_ColourG = 1.0f;
float cScreenTint::m_ColourB = 1.0f;
float cScreenTint::m_FillR = 0.0f;
float cScreenTint::m_FillG = 0.0f;
float cScreenTint::m_FillB = 0.0f;
float cScreenTint::m_XNColourR = 1.0f;
float cScreenTint::m_XNColourG = 1.0f;
float cScreenTint::m_XNColourB = 1.0f;
float cScreenTint::m_XNLerp = 0.0f;
int cScreenTint::m_LightningEnable = 1;
int cScreenTint::m_FrameId = -1;
float cScreenTint::m_LightningChance = 0.0f;
int cScreenTint::m_LightningFadeIn = 2;
int cScreenTint::m_LightningFadeOut = 2;
int cScreenTint::m_LightningFadeIn2 = 2;
int cScreenTint::m_LightningFadeIn3 = 7;
float cScreenTint::m_LightningScale = 0.4f;
float cScreenTint::m_LightningScale2 = 1.0f;
float cScreenTint::m_LightningScale3 = 0.5f;
float cScreenTint::m_LightningColourR = 1.584f;
float cScreenTint::m_LightningColourG = 1.905f;
float cScreenTint::m_LightningColourB = 1.998f;
float cScreenTint::m_LightningColour2R = 0.3333f;
float cScreenTint::m_LightningColour2G = 0.43f;
float cScreenTint::m_LightningColour2B = 1.99f;
float cScreenTint::m_LightningColour3R = 0.75f;
float cScreenTint::m_LightningColour3G = 0.75f;
float cScreenTint::m_LightningColour3B = 2.0f;
int cScreenTint::m_GammaEnable = 1;
float cScreenTint::m_GammaPower = 1.0f;
float cScreenTint::m_GammaColourR = 1.0f;
float cScreenTint::m_GammaColourG = 1.0f;
float cScreenTint::m_GammaColourB = 1.0f;
float cScreenTint::m_GammaFillR = 0.0f;
float cScreenTint::m_GammaFillG = 0.0f;
float cScreenTint::m_GammaFillB = 0.0f;
int cScreenTint::m_OldGammaEnable = 1;
float cScreenTint::m_OldGammaPower = 0.0f;
float cScreenTint::m_OldGammaColourR = 0.0f;
float cScreenTint::m_OldGammaColourG = 0.0f;
float cScreenTint::m_OldGammaColourB = 0.0f;
float cScreenTint::m_OldGammaFillR = 0.0f;
float cScreenTint::m_OldGammaFillG = 0.0f;
float cScreenTint::m_OldGammaFillB = 0.0f;
int cScreenTint::m_lightningFrame = -1;
float cScreenTint::m_lightningBrightness = 0.0f;
float cScreenTint::m_redColour = 0.0f;
float cScreenTint::m_greenColour = 0.0f;
float cScreenTint::m_blueColour = 0.0f;
int cScreenTint::m_blendMode = 0;
float cScreenTint::m_flashDistance = 0.0f;
int cScreenTint::m_timeTillThunder = -1;

INCLUDE_ASM("render/screentint", update__11cScreenTint);

INCLUDE_ASM("render/screentint", DoLightningFlash__11cScreenTintf);
#ifdef SKIP_ASM
// Starts a lightning flash at the given distance; the thunder follows after a delay that grows with it.
void cScreenTint::DoLightningFlash(float distance)
{
    if (m_LightningEnable) {
        m_lightningFrame = 0;
        m_lightningBrightness = 0.0f;
        m_flashDistance = distance;
        m_timeTillThunder = (int)(distance * 0.0018072289f); // 0.6 / 332
    }
}
#endif

INCLUDE_ASM("render/screentint", PlayThunder__11cScreenTint);
#ifdef SKIP_ASM
// True once per lightning: a thunder clap is queued when lightning is on and none is pending.
bool cScreenTint::PlayThunder()
{
    if (m_LightningEnable && m_timeTillThunder == 0) {
        m_timeTillThunder = -1;
        return true;
    }
    return false;
}
#endif
