#ifndef RENDER_RENDERTOGGLES_H
#define RENDER_RENDERTOGGLES_H

#include "common.h"

// Debug-menu render switches (PSP names).
class cRenderToggles {
public:
    static int& AIUpdatesPerRender() { return m_AIUpdatesPerRender; }
    static int& DebugGameModeInfo() { return m_DebugGameModeInfo; }
    static int& DebugInfo() { return m_DebugInfo; }
    static int& DebugNISMemInfo() { return m_DebugNISMemInfo; }
    static int& Disable3DSprites() { return m_Disable3DSprites; }
    static int& DisableAIVisualFX() { return m_DisableAIVisualFX; }
    static int& DisableBoardTrail() { return m_DisableBoardTrail; }
    static int& DisableBoardWake() { return m_DisableBoardWake; }
    static int& DisableBoundingBoxes() { return m_DisableBoundingBoxes; }
    static int& DisableDynamicColourEmitters() { return m_DisableDynamicColourEmitters; }
    static int& DisableDynamicEmitters() { return m_DisableDynamicEmitters; }
    static int& DisableHUD() { return m_DisableHUD; }
    static int& DisableLineStrips() { return m_DisableLineStrips; }
    static int& DisableMeshes() { return m_DisableMeshes; }
    static int& DisablePatches() { return m_DisablePatches; }
    static int& DisablePlayerStrips() { return m_DisablePlayerStrips; }
    static int& DisableSkyBox() { return m_DisableSkyBox; }
    static int& DisableSnowFall() { return m_DisableSnowFall; }
    static int& DisableSprites() { return m_DisableSprites; }
    static int& DisableStaticEmitters() { return m_DisableStaticEmitters; }
    static int& DisableTriStrips() { return m_DisableTriStrips; }
    static int& DisplayRenderStats() { return m_DisplayRenderStats; }
    static int& ProfileIndividualFX() { return m_ProfileIndividualFX; }
    static int& ResetStats() { return m_ResetStats; }
    static int& TestSurfaceTypes() { return m_TestSurfaceTypes; }
    // Passes m_AIUpdatesPerRender to the graphics manager and clears m_ResetStats (the PS2 build has no stats reset).
    static void update();

    static int m_AIUpdatesPerRender;
    static int m_DisplayRenderStats;
    static int m_ResetStats;
    static int m_UseSmallTexture0;
    static int m_UseSmallTexture1;
    static int m_DisablePatches;
    static int m_DisablePatchReflection;
    static int m_DisablePatchShadow;
    static int m_DisableSparkles;
    static int m_DisableLineStrips;
    static int m_DisableTriStrips;
    static int m_DisableTransformStrips;
    static int m_DisableMeshes;
    static int m_DisableMeshReflection;
    static int m_DisableStaticEmitters;
    static int m_DisableDynamicEmitters;
    static int m_DisableDynamicColourEmitters;
    static int m_DisableSprites;
    static int m_Disable3DSprites;
    static int m_DisableTextureRects;
    static int m_DisablePlayerStrips;
    static int m_DisableShadows;
    static int m_DisableBoardTrail;
    static int m_DisableAIBoardTrail;
    static int m_DisableVisibilityRects;
    static int m_DisableSnowFall;
    static int m_DisableBoardWake;
    static int m_DisableSkyBox;
    static int m_DisableCharacterSpecular;
    static int m_DisableAIVisualFX;
    static int m_DisableBoundingBoxes;
    static int m_UseReflectionVector;
    static int m_DisableHUD;
    static int m_TestTunnel;
    static float m_ParticleSizeScale;
    static int m_TestSurfaceTypes;
    static int m_SoftwareDynamicParticleSystems;
    static int m_TempInt;
    static float m_Prog2x;
    static float m_Prog2y;
    static float m_Prog2z;
    static float m_Prog2w;
    static int m_DebugInfo;
    static int m_DebugNISMemInfo;
    static int m_DebugGameModeInfo;
    static int m_ProfileIndividualFX;
    static int m_ShowSurfaceTypes;
};

#endif /* RENDER_RENDERTOGGLES_H */
