#ifndef CFM_SAV_RENDER_H
#define CFM_SAV_RENDER_H

#include "common.h"
#include "argb.h"

// The Render_* group of cfm_sav.h's tunable colours (see there). The PSP build's cfm_sav groups its tunables by
// namespace: Camera_*, Physics_*, Render_*, Surface_* (Surface_Physics_*, Surface_Render_*), then FE_HUD_* (e.g. the
// unit at PSP 0x4F0C00: Render_* from 0x4F0C74, Surface_* from 0x4F0D84, FE_HUD_* from 0x4F14B0). On the PS2 only
// the colours (and the curves a unit uses) need building, so a unit's Surface_* objects (func_00315A20's surface
// slip-friction curves) fall between this group and FE_HUD_*; cfm_sav.h includes this first.
#ifdef SKIP_ASM
namespace cfm_sav {
    static tARGB Render_Halo_SUN_kSunColour = tARGB(1.0f, 1.0f, 1.0f, 0.5f);
    static tARGB Render_Halo_SUN_LENS0_kLens0Colour = tARGB(0.499868f, 1.0f, 1.0f, 0.0f);
    static tARGB Render_Halo_SUN_LENS1_kLens1Colour = tARGB(0.129517f, 1.0f, 1.0f, 0.0f);
    static tARGB Render_Halo_SUN_LENS2_kLens2Colour = tARGB(0.224269f, 0.940231f, 0.542506f, 0.000403f);
    static tARGB Render_Halo_SUN_LENS3_kLens3Colour = tARGB(0.465208f, 0.321705f, 0.994344f, 0.0f);
    static tARGB Render_Halo_SUN_LENS4_kLens4Colour = tARGB(0.177926f, 1.0f, 1.0f, 0.0f);
    static tARGB Render_Halo_SUN_LENS5_kLens5Colour = tARGB(0.441174f, 0.413886f, 0.321126f, 0.439824f);
    static tARGB Render_Halo_SUN_LENS6_kLens6Colour = tARGB(0.500997f, 0.248496f, 1.0f, 1.0f);
    static tARGB Render_Halo_SUN_LENS7_kLens7Colour = tARGB(0.276873f, 0.639562f, 0.134239f, 0.0f);
    static tARGB Render_Halo_SUN_LENS8_kLens8Colour = tARGB(0.893644f, 0.526347f, 0.505145f, 0.86873f);
    static tARGB Render_Irradiance_kAmbientModulate = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB Render_Sky_kSkyColor = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    static tARGB Render_VisualFX_RenderState_ColourScale = tARGB(1.0f, 0.55f, 0.535f, 0.55f);
    static tARGB Render_VisualFX_RenderState_kDefaultGroundColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB Render_VisualFX_RenderState_kDefaultLightMapColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
} // namespace cfm_sav
#endif

#endif /* CFM_SAV_RENDER_H */
