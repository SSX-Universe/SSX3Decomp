#ifdef SKIP_ASM
#pragma implementation "graphicsman.h"
#endif
#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/graphicsman.h"

INCLUDE_ASM("render/graphicsman", SetScreenOffset__12cGraphicsManii);
#ifdef SKIP_ASM
void cGraphicsMan::SetScreenOffset(int x, int y)
{
    m_screenOffset.x = x;
    m_screenOffset.y = y;
}
#endif

INCLUDE_ASM("render/graphicsman", GetScreenXOffset__12cGraphicsMan);
#ifdef SKIP_ASM
int cGraphicsMan::GetScreenXOffset()
{
    return (int)m_screenOffset.x;
}
#endif

INCLUDE_ASM("render/graphicsman", GetScreenYOffset__12cGraphicsMan);
#ifdef SKIP_ASM
int cGraphicsMan::GetScreenYOffset()
{
    return (int)m_screenOffset.y;
}
#endif

INCLUDE_ASM("render/graphicsman", SetAIUpdatesPerRender__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::SetAIUpdatesPerRender(int updates) {}
#endif

INCLUDE_ASM("render/graphicsman", IsRenderReady__12cGraphicsMan);
#ifdef SKIP_ASM
bool cGraphicsMan::IsRenderReady()
{
    return true;
}
#endif

INCLUDE_ASM("render/graphicsman", IsRenderIdle__12cGraphicsMan);
#ifdef SKIP_ASM
bool cGraphicsMan::IsRenderIdle()
{
    return true;
}
#endif

INCLUDE_ASM("render/graphicsman", SetNumViews__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::SetNumViews(int numViews)
{
    mNumViews = numViews;
}
#endif

INCLUDE_ASM("render/graphicsman", GetNumViews__C12cGraphicsMan);
#ifdef SKIP_ASM
int cGraphicsMan::GetNumViews() const
{
    return mNumViews;
}
#endif

INCLUDE_ASM("render/graphicsman", SetViewIndex__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::SetViewIndex(int viewIndex)
{
    mViewIndex = viewIndex;
}
#endif

INCLUDE_ASM("render/graphicsman", GetViewIndex__C12cGraphicsMan);
#ifdef SKIP_ASM
int cGraphicsMan::GetViewIndex() const
{
    return mViewIndex;
}
#endif

INCLUDE_ASM("render/graphicsman", setSpecularTextureId__12cGraphicsMani19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setSpecularTextureId(int value, eRenderStateQueryId id)
{
    m_SpecularTextureId[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getSpecularTextureId__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
int cGraphicsMan::getSpecularTextureId(eRenderStateQueryId id) const
{
    return m_SpecularTextureId[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setPatchSpecularTextureId__12cGraphicsMani19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setPatchSpecularTextureId(int value, eRenderStateQueryId id)
{
    m_PatchSpecularTextureId[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getPatchSpecularTextureId__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
int cGraphicsMan::getPatchSpecularTextureId(eRenderStateQueryId id) const
{
    return m_PatchSpecularTextureId[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setSnowSparkleTextureId__12cGraphicsMani19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setSnowSparkleTextureId(int value, eRenderStateQueryId id)
{
    m_SnowSparkleTextureId[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getSnowSparkleTextureId__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
int cGraphicsMan::getSnowSparkleTextureId(eRenderStateQueryId id) const
{
    return m_SnowSparkleTextureId[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setRimTextureId__12cGraphicsMani19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setRimTextureId(int value, eRenderStateQueryId id)
{
    m_RimTextureId[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getRimTextureId__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
int cGraphicsMan::getRimTextureId(eRenderStateQueryId id) const
{
    return m_RimTextureId[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setisInNIS__12cGraphicsMani19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setisInNIS(int value, eRenderStateQueryId id)
{
    m_isInNIS[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getisInNIS__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
int cGraphicsMan::getisInNIS(eRenderStateQueryId id) const
{
    return m_isInNIS[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setSnowSparkleDensity__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setSnowSparkleDensity(float value, eRenderStateQueryId id)
{
    m_SnowSparkleDensity[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getSnowSparkleDensity__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getSnowSparkleDensity(eRenderStateQueryId id) const
{
    return m_SnowSparkleDensity[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setDrawDistance__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setDrawDistance(float value, eRenderStateQueryId id)
{
    m_DrawDistance[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getDrawDistance__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getDrawDistance(eRenderStateQueryId id) const
{
    return m_DrawDistance[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setFogDensity__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setFogDensity(float value, eRenderStateQueryId id)
{
    m_FogDensity[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getFogDensity__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getFogDensity(eRenderStateQueryId id) const
{
    return m_FogDensity[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setFogColourR__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setFogColourR(float value, eRenderStateQueryId id)
{
    m_FogColourR[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getFogColourR__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getFogColourR(eRenderStateQueryId id) const
{
    return m_FogColourR[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setFogColourG__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setFogColourG(float value, eRenderStateQueryId id)
{
    m_FogColourG[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getFogColourG__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getFogColourG(eRenderStateQueryId id) const
{
    return m_FogColourG[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setFogColourB__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setFogColourB(float value, eRenderStateQueryId id)
{
    m_FogColourB[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getFogColourB__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getFogColourB(eRenderStateQueryId id) const
{
    return m_FogColourB[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setFogNear__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setFogNear(float value, eRenderStateQueryId id)
{
    m_FogNear[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getFogNear__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getFogNear(eRenderStateQueryId id) const
{
    return m_FogNear[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setFogFar__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setFogFar(float value, eRenderStateQueryId id)
{
    m_FogFar[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getFogFar__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getFogFar(eRenderStateQueryId id) const
{
    return m_FogFar[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setScreenTintScaleR__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setScreenTintScaleR(float value, eRenderStateQueryId id)
{
    m_ScreenTintScaleR[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getScreenTintScaleR__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getScreenTintScaleR(eRenderStateQueryId id) const
{
    return m_ScreenTintScaleR[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setScreenTintScaleG__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setScreenTintScaleG(float value, eRenderStateQueryId id)
{
    m_ScreenTintScaleG[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getScreenTintScaleG__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getScreenTintScaleG(eRenderStateQueryId id) const
{
    return m_ScreenTintScaleG[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setScreenTintScaleB__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setScreenTintScaleB(float value, eRenderStateQueryId id)
{
    m_ScreenTintScaleB[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getScreenTintScaleB__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getScreenTintScaleB(eRenderStateQueryId id) const
{
    return m_ScreenTintScaleB[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setScreenTintOffsetR__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setScreenTintOffsetR(float value, eRenderStateQueryId id)
{
    m_ScreenTintOffsetR[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getScreenTintOffsetR__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getScreenTintOffsetR(eRenderStateQueryId id) const
{
    return m_ScreenTintOffsetR[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setScreenTintOffsetG__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setScreenTintOffsetG(float value, eRenderStateQueryId id)
{
    m_ScreenTintOffsetG[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getScreenTintOffsetG__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getScreenTintOffsetG(eRenderStateQueryId id) const
{
    return m_ScreenTintOffsetG[id];
}
#endif

INCLUDE_ASM("render/graphicsman", setScreenTintOffsetB__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setScreenTintOffsetB(float value, eRenderStateQueryId id)
{
    m_ScreenTintOffsetB[id] = value;
}
#endif

INCLUDE_ASM("render/graphicsman", getScreenTintOffsetB__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getScreenTintOffsetB(eRenderStateQueryId id) const
{
    return m_ScreenTintOffsetB[id];
}
#endif

INCLUDE_ASM("render/graphicsman", GetTexel__12cGraphicsManUiff13eGMFilterMode);
#ifdef SKIP_ASM
// Not implemented here: always returns opaque magenta.
tARGB cGraphicsMan::GetTexel(unsigned int texture, float u, float v, eGMFilterMode filter)
{
    return tARGB(1.0f, 1.0f, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("render/graphicsman", RemoveScreenGrabTexture__12cGraphicsManR17tScreenGrabHandle);

INCLUDE_ASM("render/graphicsman", TakeScreenGrab__12cGraphicsManRC17tScreenGrabHandle);

INCLUDE_ASM("render/graphicsman", SetActiveDrawState__12cGraphicsManRC10sDrawState);

INCLUDE_ASM("render/graphicsman", ActiveDrawState__C12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", SetActiveTexture__12cGraphicsManiUi);

INCLUDE_ASM("render/graphicsman", SetDefaultDrawState__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", SetDrawState__12cGraphicsManRC10sDrawState);

INCLUDE_ASM("render/graphicsman", CurrentDrawState__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", CurrentDrawState__C12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", SetDepthMask__12cGraphicsMani);

INCLUDE_ASM("render/graphicsman", SetDrawLayer__12cGraphicsMani);

INCLUDE_ASM("render/graphicsman", SetConstantColour__12cGraphicsManG5tARGBi);

INCLUDE_ASM("render/graphicsman", func_00394418__12cGraphicsManG5tARGBi);

INCLUDE_ASM("render/graphicsman", SetBlendMode__12cGraphicsManiUi);

INCLUDE_ASM("render/graphicsman", SetAlphaSort__12cGraphicsManiUi);

INCLUDE_ASM("render/graphicsman", SetTextureClamp__12cGraphicsManiUi);

INCLUDE_ASM("render/graphicsman", SetAlphaSortKey__12cGraphicsManUi);

INCLUDE_ASM("render/graphicsman", GetDrawLayer__C12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", GetBlendMode__C12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", GetAlphaSort__C12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", GetAlphaSortRef__C12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", ClearProjTextures__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", AddProjectiveTexture__12cGraphicsManRC8t4VectorRC8t4MatrixT2fi);

INCLUDE_ASM("render/graphicsman", RenderLineStrip__12cGraphicsManiPcf);

INCLUDE_ASM("render/graphicsman", RenderBoardTrail__12cGraphicsManRC8t3VectorP15tColourUVVertexPUsiT3iT3i);

INCLUDE_ASM("render/graphicsman", RenderMultipleBoardTrails__12cGraphicsManP15BoardTrailInfoTi);

INCLUDE_ASM("render/graphicsman", RenderBoardWake__12cGraphicsManPP16tBoardWakeVertexiiiiff);

INCLUDE_ASM("render/graphicsman", SetShinyBoarder__12cGraphicsManb);

INCLUDE_ASM("render/graphicsman", GetNumTexRefs__C12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", GetTexRef__C12cGraphicsMani);

INCLUDE_ASM("render/graphicsman", DrawCharShadowModel__12cGraphicsManPC15tMdfModelHeaderPCcRC5tARGB);

INCLUDE_ASM("render/graphicsman", SectionLoaded__12cGraphicsManUi);

INCLUDE_ASM("render/graphicsman", InitGlobalBuffer__12cGraphicsManP13tGlobalBufferPC11tResourceID);

INCLUDE_ASM("render/graphicsman", PurgeGlobalBuffer__12cGraphicsManPC11tResourceID);

INCLUDE_ASM("render/graphicsman", InitGlobalRGBBuffer__12cGraphicsManP13tGlobalBufferPC11tResourceID);

INCLUDE_ASM("render/graphicsman", PurgeGlobalRGBBuffer__12cGraphicsManPC11tResourceID);

INCLUDE_ASM("render/graphicsman", PurgeMeshData__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", RemapModelMaterialId__12cGraphicsManP15tMdfModelHeaderPcT2i);

INCLUDE_ASM("render/graphicsman", ResolveCharModel__12cGraphicsManP15tMdfModelHeaderPcPiRiP17tMdfBlendedMatrixPf);

INCLUDE_ASM("render/graphicsman", InitCharModelPart__12cGraphicsManP15tMdfModelHeaderiP17tMdfBlendedMatrixPC8t4Matrix);

INCLUDE_ASM("render/graphicsman", GenerateBlendedMatrices__12cGraphicsManPC8t4MatrixPiPC17tMdfBlendedMatrixiP8t4Matrix);

INCLUDE_ASM("render/graphicsman", PurgeCharModel__12cGraphicsManP15tMdfModelHeader);

INCLUDE_ASM("render/graphicsman", PurgeCharModels__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", getCurrentFrameCount__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", UpdateFullScreenEffects__12cGraphicsMani);

INCLUDE_ASM("render/graphicsman", RenderFullScreenEffects__12cGraphicsMani);

INCLUDE_ASM("render/graphicsman", getGraphicsMan__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", SetSpecID__12cGraphicsMani);

INCLUDE_ASM("render/graphicsman", GetSpecID__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", SetCharSpecID__12cGraphicsManii);

INCLUDE_ASM("render/graphicsman", GetCharSpecID__12cGraphicsMani);

INCLUDE_ASM("render/graphicsman", SetPatchSpecID__12cGraphicsMani);

INCLUDE_ASM("render/graphicsman", GetPatchSpecID__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", SkipNextPageFlip__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", loadexecpurge__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", SetPixelTest__12cGraphicsManiiUi);

INCLUDE_ASM("render/graphicsman", SetTexture__12cGraphicsManiUi);

INCLUDE_ASM("render/graphicsman", PushDrawState__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", PopDrawState__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", DrawStateChanged__12cGraphicsMan);

INCLUDE_ASM("render/graphicsman", setEffectTexMap__12cGraphicsManii);

INCLUDE_ASM("render/graphicsman", getEffectTexMap__C12cGraphicsMani);

INCLUDE_ASM("render/graphicsman", getIntensity__12cGraphicsManfi);

INCLUDE_ASM("render/graphicsman", getIntensityInv__12cGraphicsManfi);

INCLUDE_ASM("render/graphicsman", calcLightPowf__12cGraphicsManfi);

INCLUDE_ASM("render/graphicsman", adjustDistanceIntensity__12cGraphicsManff);
