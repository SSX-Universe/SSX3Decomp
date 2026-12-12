#ifndef CMRENDER_H
#define CMRENDER_H

// Tuning constants (confman, namespace cfm_sav), named from the SSX 3 GameCube build's confman headers; the
// PS2 values are the same. Only the constants the decompiled code uses are listed. They fold into each
// unit's .lit4 like plain literals. The Render_* colours (file statics) are in cfm_sav_render.h.
namespace cfm_sav {
    const float Render_AttachedFX_02BOEHandFire_Render_AttachedFX_02BOEHandFire_Life = 0.16501001f;
    const float Render_AttachedFX_03BOEHandFlare_Render_AttachedFX_03BOEHandFlare_Size = 55.55201f;
    const float Render_AttachedFX_05BOEBoardSmoke_Render_AttachedFX_05BOEBoardSmoke_EndColB = 0.1075f;
    const float Render_AttachedFX_05BOEBoardSmoke_Render_AttachedFX_05BOEBoardSmoke_EndColR = 0.098750003f;
    const float Render_AttachedFX_05BOEBoardSmoke_Render_AttachedFX_05BOEBoardSmoke_StartColR = 0.39950001f;
    const float Render_AttachedFX_06BoltOnEmitter_Render_AttachedFX_06BoltOnEmitter_RotatedOffsetY = -13.75f;
    const float Render_AttachedFX_10BoltOnEmitter_Render_AttachedFX_10BoltOnEmitter_R1R = 0.3515f;
    const float Render_AttachedFX_11BoltOnEmitter_Render_AttachedFX_11BoltOnEmitter_R1B = 0.44850001f;
    const float Render_AttachedFX_11BoltOnEmitter_Render_AttachedFX_11BoltOnEmitter_R1G = 0.43625f;
    const float Render_AttachedFX_11BoltOnEmitter_Render_AttachedFX_11BoltOnEmitter_R1R = 0.4395f;
    const float Render_AttachedFX_11BoltOnEmitter_Render_AttachedFX_11BoltOnEmitter_StartColA = 0.56375003f;
    const float Render_AttachedFX_11BoltOnEmitter_Render_AttachedFX_11BoltOnEmitter_StartColB = 0.7755f;
    const float Render_AttachedFX_11BoltOnEmitter_Render_AttachedFX_11BoltOnEmitter_StartColG = 0.75725001f;
    const float Render_AttachedFX_11BoltOnEmitter_Render_AttachedFX_11BoltOnEmitter_StartColR = 0.76525003f;
    const float Render_AttachedFX_12BoltOnEmitter_Render_AttachedFX_12BoltOnEmitter_SizeR = 10.112f;
    const float Render_AttachedFX_12BoltOnEmitter_Render_AttachedFX_12BoltOnEmitter_StartColB = 0.21975f;
    const float Render_AttachedFX_12BoltOnEmitter_Render_AttachedFX_12BoltOnEmitter_StartColG = 0.37575001f;
    const float Render_AttachedFX_13BoltOnEmitter_Render_AttachedFX_13BoltOnEmitter_EndColB = 0.28475001f;
    const float Render_AttachedFX_13BoltOnEmitter_Render_AttachedFX_13BoltOnEmitter_R1B = 0.26675001f;
    const float Render_AttachedFX_13BoltOnEmitter_Render_AttachedFX_13BoltOnEmitter_StartColA = 0.57550001f;
    const float Render_AttachedFX_13BoltOnEmitter_Render_AttachedFX_13BoltOnEmitter_StartColB = 0.66825002f;
    const float Render_AttachedFX_13BoltOnEmitter_Render_AttachedFX_13BoltOnEmitter_StartColG = 0.64850003f;
    const float Render_AttachedFX_13BoltOnEmitter_Render_AttachedFX_13BoltOnEmitter_StartColR = 0.66125f;
    const float Render_AttachedFX_14BoltOnEmitter_Render_AttachedFX_14BoltOnEmitter_R1B = 0.46650001f;
    const float Render_AttachedFX_14BoltOnEmitter_Render_AttachedFX_14BoltOnEmitter_Size = 3.52001f;
    const float Render_AttachedFX_14BoltOnEmitter_Render_AttachedFX_14BoltOnEmitter_StartColG = 0.34850001f;
    const float Render_AttachedFX_14BoltOnEmitter_Render_AttachedFX_14BoltOnEmitter_StartColR = 0.36125001f;
    const float Render_AttachedFX_17BoltOnEmitter_Render_AttachedFX_17BoltOnEmitter_NoiseChance = 0.74250001f;
    const float Render_AttachedFX_17BoltOnEmitter_Render_AttachedFX_17BoltOnEmitter_RotatedOffsetY = -15.25f;
    const float Render_AttachedFX_17BoltOnEmitter_Render_AttachedFX_17BoltOnEmitter_Size = 19.39201f;
    const float Render_AttachedFX_17BoltOnEmitter_Render_AttachedFX_17BoltOnEmitter_SizeR = 36.416f;
    const float Render_AttachedFX_17BoltOnEmitter_Render_AttachedFX_17BoltOnEmitter_StartColA = 0.4605f;
    const float Render_AttachedFX_18BoltOnEmitter_Render_AttachedFX_18BoltOnEmitter_EndColR = 0.16975001f;
    const float Render_AttachedFX_18BoltOnEmitter_Render_AttachedFX_18BoltOnEmitter_Life = 0.27250999f;
    const float Render_AttachedFX_18BoltOnEmitter_Render_AttachedFX_18BoltOnEmitter_LifeR = 0.13625f;
    const float Render_AttachedFX_18BoltOnEmitter_Render_AttachedFX_18BoltOnEmitter_R0B = 0.1665f;
    const float Render_AttachedFX_18BoltOnEmitter_Render_AttachedFX_18BoltOnEmitter_R0VX = 177.5f;
    const float Render_AttachedFX_18BoltOnEmitter_Render_AttachedFX_18BoltOnEmitter_R1R = 0.24250001f;
    const float Render_AttachedFX_18BoltOnEmitter_Render_AttachedFX_18BoltOnEmitter_RotatedOffsetX = 15.25f;
    const float Render_AttachedFX_18BoltOnEmitter_Render_AttachedFX_18BoltOnEmitter_Size = 16.25601f;
    const float Render_AttachedFX_18BoltOnEmitter_Render_AttachedFX_18BoltOnEmitter_SizeR = 11.968f;
    const float Render_AttachedFX_18BoltOnEmitter_Render_AttachedFX_18BoltOnEmitter_StartColR = 0.90275002f;
    const float Render_AttachedFX_19BoltOnEmitter_Render_AttachedFX_19BoltOnEmitter_NoiseChance = 0.47275001f;
    const float Render_Fog_kFogFadeOutDistBegin = 2499.6675f;
}

#endif
