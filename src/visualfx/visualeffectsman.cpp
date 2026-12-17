#include "common.h"
#include "visualfx/visualeffectsman.h"
#include "visualfx/boardtrailfx.h"
#include "visualfx/lightglow.h"
#include "render/graphicsman.h"
#include "render/depthfog.h"
#include "render/screentint.h"
#include "visualfx/renderstateman.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("visualfx/visualeffectsman", __17cVisualEffectsMan);
#ifdef SKIP_ASM
// The PSP build calls the cGraphicsMan setters here; the PS2 build stores into the arrays directly.
cVisualEffectsMan::cVisualEffectsMan()
{
    m_RenderToggles = 0;
    m_VisualEffectsTest = 0;
    m_LightGlow = 0;
    m_Plants = 0;
    m_DepthFog = 0;
    m_HeightFog = 0;
    m_DetailSystem = 0;
    m_ScreenTint = 0;
    m_Shadow = 0;
    m_SnowSurface = 0;
    m_BoardTrail = 0;
    m_Flags = 0;
    m_PowerUpFXToggles = 0;
    m_SnowfallToggles = 0;
    m_SplashToggles = 0;
    m_Tube = 0;
    m_PathArrow = 0;
    gVisualEffectsMan = this;
    cBoardTrail::Texture() = 0x37;
    cLightGlow::Texture() = 0x30;

    cGraphicsMan* gm = GrMan;
    gm->m_SpecularTextureId[eRSCamera0] = 0x2E;
    gm->m_PatchSpecularTextureId[eRSCamera0] = 0x31;
    gm->m_RimTextureId[eRSCamera0] = 0x2F;
    gm->m_SnowSparkleTextureId[eRSCamera0] = 0x44;
    gm->m_isInNIS[eRSCamera0] = 0;
    gm->m_isInNIS[eRSCamera1] = 0;
    gm->m_SnowSparkleDensity[eRSCamera0] = 0.0f;
    gm->m_SnowSparkleDensity[eRSCamera1] = 0.0f;
    gm->m_DrawDistance[eRSCamera0] = 0.0f;
    gm->m_DrawDistance[eRSCamera1] = 0.0f;
    gm->m_FogDensity[eRSCamera0] = 0.0f;
    gm->m_FogDensity[eRSCamera1] = 0.0f;
    gm->m_FogColourR[eRSCamera0] = 0.0f;
    gm->m_FogColourR[eRSCamera1] = 0.0f;
    gm->m_FogColourG[eRSCamera0] = 0.0f;
    gm->m_FogColourG[eRSCamera1] = 0.0f;
    gm->m_FogColourB[eRSCamera0] = 0.0f;
    gm->m_FogColourB[eRSCamera1] = 0.0f;
    gm->m_FogNear[eRSCamera0] = 0.0f;
    gm->m_FogNear[eRSCamera1] = 0.0f;
    gm->m_FogFar[eRSCamera0] = 0.0f;
    gm->m_FogFar[eRSCamera1] = 0.0f;
    gm->m_ScreenTintScaleR[eRSCamera0] = 0.0f;
    gm->m_ScreenTintScaleR[eRSCamera1] = 0.0f;
    gm->m_ScreenTintScaleG[eRSCamera0] = 0.0f;
    gm->m_ScreenTintScaleG[eRSCamera1] = 0.0f;
    gm->m_ScreenTintScaleB[eRSCamera0] = 0.0f;
    gm->m_ScreenTintScaleB[eRSCamera1] = 0.0f;
    gm->m_ScreenTintOffsetR[eRSCamera0] = 0.0f;
    gm->m_ScreenTintOffsetR[eRSCamera1] = 0.0f;
    gm->m_ScreenTintOffsetG[eRSCamera0] = 0.0f;
    gm->m_ScreenTintOffsetG[eRSCamera1] = 0.0f;
    gm->m_ScreenTintOffsetB[eRSCamera0] = 0.0f;
    gm->m_ScreenTintOffsetB[eRSCamera1] = 0.0f;
}
#endif

INCLUDE_ASM("visualfx/visualeffectsman", commonUpdate__17cVisualEffectsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
void cVisualEffectsMan::commonUpdate(eRenderStateQueryId cameraId)
{
    cGraphicsMan* grman = GrMan;

    if (!cDepthFog::m_OverrideWP) {
        cDepthFog::m_Density = cRenderStateMan::FogDensity(cameraId);
        cDepthFog::m_Exponent = 1;
        cDepthFog::m_NearPlane = cRenderStateMan::FogNear(cameraId);
        cDepthFog::m_FarPlane = cRenderStateMan::FogFar(cameraId);
        cDepthFog::m_Colour = cRenderStateMan::fogColour(cameraId);
    }

    if (!cScreenTint::m_OverrideWP) {
        cScreenTint::m_ColourR = cRenderStateMan::ScreenTintScaleR(cameraId);
        cScreenTint::m_ColourG = cRenderStateMan::ScreenTintScaleG(cameraId);
        cScreenTint::m_ColourB = cRenderStateMan::ScreenTintScaleB(cameraId);
        cScreenTint::m_FillR = cRenderStateMan::ScreenTintOffsetR(cameraId);
        cScreenTint::m_FillG = cRenderStateMan::ScreenTintOffsetG(cameraId);
        cScreenTint::m_FillB = cRenderStateMan::ScreenTintOffsetB(cameraId);
        cScreenTint::LightningChance() = cRenderStateMan::LightningChance(cameraId);
        cScreenTint::LightningEnable() = SSXApp->getGame()->getReplay()->isRecordingOrGamePlayback();
    }

    if (!cLightGlow::m_OverrideWP) {
        cLightGlow::m_PS2MinIntensity = cRenderStateMan::LightGlowCutoff(cameraId);
        cLightGlow::m_PS2ModIntensity = cRenderStateMan::LightGlowCutoffScale(cameraId);
        cLightGlow::m_PS2CopyIntensity = cRenderStateMan::LightGlowCopyIntensity(cameraId);
        cLightGlow::m_PS2FrameSrcScale = cRenderStateMan::LightGlowSourceIntensity(cameraId);
        cLightGlow::m_PS2FrameDstScale = cRenderStateMan::LightGlowFrameIntensity(cameraId);
        cLightGlow::m_PS2IntensityTex2 = cRenderStateMan::LightGlowBlend2(cameraId);
        cLightGlow::m_PS2IntensityTex3 = cRenderStateMan::LightGlowBlend3(cameraId);
    }

    grman->m_isInNIS[cameraId] = cRenderStateMan::m_inNIS;
    grman->m_SnowSparkleDensity[cameraId] = cRenderStateMan::SnowSparkleDensity(cameraId);
    grman->m_DrawDistance[cameraId] = cRenderStateMan::DrawDistance(cameraId);
    grman->m_FogDensity[cameraId] = cRenderStateMan::FogDensity(cameraId);
    grman->m_FogColourR[cameraId] = cRenderStateMan::FogColourR(cameraId);
    grman->m_FogColourG[cameraId] = cRenderStateMan::FogColourG(cameraId);
    grman->m_FogColourB[cameraId] = cRenderStateMan::FogColourB(cameraId);
    grman->m_FogNear[cameraId] = cRenderStateMan::FogNear(cameraId);
    grman->m_FogFar[cameraId] = cRenderStateMan::FogFar(cameraId);
    grman->m_ScreenTintScaleR[cameraId] = cRenderStateMan::ScreenTintScaleR(cameraId);
    grman->m_ScreenTintScaleG[cameraId] = cRenderStateMan::ScreenTintScaleG(cameraId);
    grman->m_ScreenTintScaleB[cameraId] = cRenderStateMan::ScreenTintScaleB(cameraId);
    grman->m_ScreenTintOffsetR[cameraId] = cRenderStateMan::ScreenTintOffsetR(cameraId);
    grman->m_ScreenTintOffsetG[cameraId] = cRenderStateMan::ScreenTintOffsetG(cameraId);
    grman->m_ScreenTintOffsetB[cameraId] = cRenderStateMan::ScreenTintOffsetB(cameraId);
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int cLightGlow::m_Texture = 0;
#endif
