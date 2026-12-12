#include "common.h"
#include "visualfx/visualeffectsman.h"
#include "bx/memman.h"
#include "render/visualeffect.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "render/graphicsman.h"
#include "render/rendertoggles.h"
#include "render/visualeffectstest.h"
#include "visualfx/lightglow.h"
#include "render/plants.h"
#include "render/depthfog.h"
#include "render/heightfog.h"
#include "render/detailsystem.h"
#include "render/screentint.h"
#include "render/shadow.h"
#include "render/snowsurface.h"
#include "visualfx/boardtrailfx.h"
#include "object/flagnode.h"
#include "render/powerupfxtoggles.h"
#include "render/snowfalltoggles.h"
#include "visualfx/splashfx.h"
#include "render/tube.h"
#include "visualfx/avalanche.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3B88[] = "Plants";
char D_004A3B90[] = "Shadow";
char D_004A3B98[] = "Flags";
char D_004A3BA0[] = "Tube";
// The render states update() passes commonUpdate for each view.
int kVisualEffectsViewStates[2] = {6, 7};
#endif

INCLUDE_ASM("visualfx/ps2visualeffectsman", construct__17cVisualEffectsMan);
#ifdef SKIP_ASM
cVisualEffectsMan* cVisualEffectsMan::construct()
{
    return new ("PS2VisualEffectsMan", 0, 0) cPS2VisualEffectsMan;
}
#endif

INCLUDE_ASM("visualfx/ps2visualeffectsman", __20cPS2VisualEffectsMan);
#ifdef SKIP_ASM
// Makes every effect, tagged with its member name.
cPS2VisualEffectsMan::cPS2VisualEffectsMan()
{
    m_RenderToggles = new ("RenderToggles", 0, 0) cRenderToggles;
    m_VisualEffectsTest = new ("VisualEffectsTest", 0, 0) cVisualEffectsTest;
    m_LightGlow = new ("LightGlow", 0, 0) cLightGlow;
    m_Plants = new ("Plants", 0, 0) cPlants;
    m_DepthFog = new ("DepthFog", 0, 0) cDepthFog;
    m_HeightFog = new ("HeightFog", 0, 0) cHeightFog;
    m_DetailSystem = new ("DetailSystem", 0, 0) cDetailSystem;
    m_ScreenTint = new ("ScreenTint", 0, 0) cScreenTint;
    m_Shadow = new ("Shadow", 0, 0) cShadow;
    m_SnowSurface = new ("SnowSurface", 0, 0) cSnowSurface;
    m_BoardTrail = new ("BoardTrail", 0, 0) cBoardTrail;
    m_Flags = new ("Flags", 0, 0) cFlags;
    m_PowerUpFXToggles = new ("PowerUpFXToggles", 0, 0) cPowerUpFXToggles;
    m_SnowfallToggles = new ("SnowfallToggles", 0, 0) cSnowfallToggles;
    m_SplashToggles = new ("SplashToggles", 0, 0) cSplashToggles;
    m_Tube = new ("Tube", 0, 0) cTube;
    m_PathArrow = new ("PathArrow", 0, 0) cPathArrow;
}
#endif

INCLUDE_ASM("visualfx/ps2visualeffectsman", _$_20cPS2VisualEffectsMan);
#ifdef SKIP_ASM
// Deletes every effect through cVisualEffect's virtual destructor, in member order.
cPS2VisualEffectsMan::~cPS2VisualEffectsMan()
{
    delete m_RenderToggles;
    delete m_VisualEffectsTest;
    delete m_LightGlow;
    delete m_Plants;
    delete m_DepthFog;
    delete m_HeightFog;
    delete m_DetailSystem;
    delete m_ScreenTint;
    delete m_Shadow;
    delete m_SnowSurface;
    delete m_BoardTrail;
    delete m_Flags;
    delete m_PowerUpFXToggles;
    delete m_SnowfallToggles;
    delete m_SplashToggles;
    delete m_Tube;
    delete m_PathArrow;
}
#endif

INCLUDE_ASM("visualfx/ps2visualeffectsman", update__20cPS2VisualEffectsMan);
#ifdef SKIP_ASM
// Updates every effect, then each view's render state and full-screen effects.
void cPS2VisualEffectsMan::update()
{
    static const int viewRenderStates[2] = {6, 7};
    m_RenderToggles->update();
    m_VisualEffectsTest->update();
    m_LightGlow->update();
    m_Plants->update();
    m_DepthFog->update();
    m_HeightFog->update();
    m_DetailSystem->update();
    m_ScreenTint->update();
    m_Shadow->update();
    m_SnowSurface->update();
    m_BoardTrail->update();
    m_Flags->update();
    m_PowerUpFXToggles->update();
    m_SnowfallToggles->update();
    m_SplashToggles->update();
    m_Tube->update();
    m_PathArrow->update();
    for (int i = 0; i < static_cast<int>(SSXApp->getGame()->ViewMan->getNumView()); i++) {
        commonUpdate(static_cast<eRenderStateQueryId>(viewRenderStates[i]));
        cGraphicsMan::getGraphicsMan()->UpdateFullScreenEffects(i);
    }
}
#endif

INCLUDE_ASM("visualfx/ps2visualeffectsman", render__20cPS2VisualEffectsMan);
#ifdef SKIP_ASM
// Renders every effect, in member order (they all share cVisualEffect's virtual interface).
void cPS2VisualEffectsMan::render()
{
    m_RenderToggles->render();
    m_VisualEffectsTest->render();
    m_LightGlow->render();
    m_Plants->render();
    m_DepthFog->render();
    m_HeightFog->render();
    m_DetailSystem->render();
    m_ScreenTint->render();
    m_Shadow->render();
    m_SnowSurface->render();
    m_BoardTrail->render();
    m_Flags->render();
    m_PowerUpFXToggles->render();
    m_SnowfallToggles->render();
    m_SplashToggles->render();
    m_Tube->render();
    m_PathArrow->render();
}
#endif

#ifdef SKIP_ASM
// Defined at the end of the file, after the functions that read it (the linked build takes it from the asm piece).
int kVisualEffectsViewStates[2] = {6, 7};
#endif
