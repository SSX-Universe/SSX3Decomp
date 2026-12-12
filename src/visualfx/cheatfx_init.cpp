#include "common.h"
#include "confman/cfm_def.h"

INCLUDE_ASM("visualfx/cheatfx_init", func_002F6B88__Fii);
#ifdef SKIP_ASM
// The visual effects' static initialiser and destroyer (DevvyDont: visualfx/worldlightman.cpp), written as the
// unit's objects in retail order. Its symbol gets this name through config/static_inits.txt.
#include "confman/cfm_sav.h"
#include "visualfx/angerfx.h"

#include "animation/animsequencer.h"
static tAnimID kAnimIDInvalid(-1, -1);

// The anger effect's colours by aggression level (4 or more, 3, 2, below).
tARGB gAngerColour1(1.0f, 1.0f, 0.0f, 0.0f);
tARGB gAngerColour2(1.0f, 1.0f, 0.5f, 0.0f);
tARGB gAngerColour3(1.0f, 1.0f, 1.0f, 0.0f);
tARGB gAngerColour4(1.0f, 1.0f, 1.0f, 1.0f);

#include "worldpainter/worldpainterquery.h"
#include "ui/uivector.h"
#include "visualfx/avalanche.h"
#include "visualfx/renderstateman.h"
#include "eamath.h"

// The avalanche's vertex buffers (cAvalanche::render and its collision drawing).
tBxVertex vertlist[2048];
tBxVertex collisionvertlist[64];
tActiveAvalancheNode cAvalanche::m_activeNodes[64];

// The player indicator beam's pulse rate, a full turn a second.
float kBeamPulseRate = deg2rad(360.0f);

tRenderState cRenderStateMan::m_state[kNumRenderStateQueryIds];
tWPNameField cRenderStateMan::m_customIrradiance;

// The effects' colours, each after a fixed colour of its own (unnamed): the copies take cfm_sav's render colours.
tARGB cfm_def::Render_VisualFX_RenderState_ColourScale = tARGB(1.0f, 0.55f, 0.535f, 0.55f);
tARGB ColourScale = cfm_sav::Render_VisualFX_RenderState_ColourScale;
tARGB cfm_def::Render_VisualFX_RenderState_kDefaultGroundColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
tARGB kDefaultGroundColour = cfm_sav::Render_VisualFX_RenderState_kDefaultGroundColour;
tARGB cfm_def::Render_VisualFX_RenderState_kDefaultLightMapColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
tARGB kDefaultLightMapColour = cfm_sav::Render_VisualFX_RenderState_kDefaultLightMapColour;
// The splash screen's centre (defined between the colour pairs: retail sets it there).
t2Vector kSplashScreenCenter(320.0f, 240.0f);
tARGB cfm_def::Render_Halo_SUN_kSunColour = tARGB(tRGB(1.0f, 1.0f, 0.5f));
tARGB kSunColour = cfm_sav::Render_Halo_SUN_kSunColour;
tARGB cfm_def::Render_Halo_SUN_LENS0_kLens0Colour = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
tARGB kLens0Colour = cfm_sav::Render_Halo_SUN_LENS0_kLens0Colour;
tARGB cfm_def::Render_Halo_SUN_LENS1_kLens1Colour = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
tARGB kLens1Colour = cfm_sav::Render_Halo_SUN_LENS1_kLens1Colour;
tARGB cfm_def::Render_Halo_SUN_LENS2_kLens2Colour = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
tARGB kLens2Colour = cfm_sav::Render_Halo_SUN_LENS2_kLens2Colour;
tARGB cfm_def::Render_Halo_SUN_LENS3_kLens3Colour = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
tARGB kLens3Colour = cfm_sav::Render_Halo_SUN_LENS3_kLens3Colour;
tARGB cfm_def::Render_Halo_SUN_LENS4_kLens4Colour = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
tARGB kLens4Colour = cfm_sav::Render_Halo_SUN_LENS4_kLens4Colour;
tARGB cfm_def::Render_Halo_SUN_LENS5_kLens5Colour = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
tARGB kLens5Colour = cfm_sav::Render_Halo_SUN_LENS5_kLens5Colour;
tARGB cfm_def::Render_Halo_SUN_LENS6_kLens6Colour = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
tARGB kLens6Colour = cfm_sav::Render_Halo_SUN_LENS6_kLens6Colour;
tARGB cfm_def::Render_Halo_SUN_LENS7_kLens7Colour = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
tARGB kLens7Colour = cfm_sav::Render_Halo_SUN_LENS7_kLens7Colour;
tARGB cfm_def::Render_Halo_SUN_LENS8_kLens8Colour = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
tARGB kLens8Colour = cfm_sav::Render_Halo_SUN_LENS8_kLens8Colour;
#endif

INCLUDE_ASM("visualfx/cheatfx_init", getIdentityMatrix__Fv);
#ifdef SKIP_ASM
#include "vector.h"

// Returns the identity matrix (no caller in retail).
const t4Matrix* getIdentityMatrix()
{
    return &t4Matrix::Identity;
}
#endif

INCLUDE_ASM("visualfx/cheatfx_init", func_002F7A60__Fv);
#ifdef SKIP_ASM
void func_002F7A60() {}
#endif

#include "render/particle.h"

INCLUDE_ASM("visualfx/cheatfx_init", __16tParticleEmitter);
#ifdef SKIP_ASM
tParticleEmitter::tParticleEmitter()
{
}
#endif
