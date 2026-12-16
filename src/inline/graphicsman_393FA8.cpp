// Out-of-line copies of the inlines in graphicsman.h (see docs/decomp_workflow.md, "Inline copies"): every function
// here is a .gnu.linkonce.t section in July 17. The real render/graphicsman.cpp is the code at 0x3691F8.
#ifdef SKIP_ASM
#pragma implementation "graphicsman.h"
#endif
#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/graphicsman.h"

#include "render/graphicsman.h"

INCLUDE_ASM("inline/graphicsman_393FA8", SetDTV__12cGraphicsManb);
#ifdef SKIP_ASM
void cGraphicsMan::SetDTV(bool dtv) {}
#endif

#include "render/graphicsman.h"

INCLUDE_ASM("inline/graphicsman_393FA8", GetDTV__C12cGraphicsMan);
#ifdef SKIP_ASM
// The base graphics manager has no DTV mode (PSP name).
bool cGraphicsMan::GetDTV() const
{
    return false;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", SetScreenOffset__12cGraphicsManii);
#ifdef SKIP_ASM
void cGraphicsMan::SetScreenOffset(int x, int y)
{
    m_screenOffset.x = x;
    m_screenOffset.y = y;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", GetScreenXOffset__12cGraphicsMan);
#ifdef SKIP_ASM
int cGraphicsMan::GetScreenXOffset()
{
    return (int)m_screenOffset.x;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", GetScreenYOffset__12cGraphicsMan);
#ifdef SKIP_ASM
int cGraphicsMan::GetScreenYOffset()
{
    return (int)m_screenOffset.y;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", SetAIUpdatesPerRender__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::SetAIUpdatesPerRender(int updates) {}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", IsRenderReady__12cGraphicsMan);
#ifdef SKIP_ASM
bool cGraphicsMan::IsRenderReady()
{
    return true;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", IsRenderIdle__12cGraphicsMan);
#ifdef SKIP_ASM
bool cGraphicsMan::IsRenderIdle()
{
    return true;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", SetNumViews__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::SetNumViews(int numViews)
{
    mNumViews = numViews;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", GetNumViews__C12cGraphicsMan);
#ifdef SKIP_ASM
int cGraphicsMan::GetNumViews() const
{
    return mNumViews;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", SetViewIndex__12cGraphicsMani);
#ifdef SKIP_ASM
void cGraphicsMan::SetViewIndex(int viewIndex)
{
    mViewIndex = viewIndex;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", GetViewIndex__C12cGraphicsMan);
#ifdef SKIP_ASM
int cGraphicsMan::GetViewIndex() const
{
    return mViewIndex;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setSpecularTextureId__12cGraphicsMani19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setSpecularTextureId(int value, eRenderStateQueryId id)
{
    m_SpecularTextureId[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getSpecularTextureId__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
int cGraphicsMan::getSpecularTextureId(eRenderStateQueryId id) const
{
    return m_SpecularTextureId[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setPatchSpecularTextureId__12cGraphicsMani19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setPatchSpecularTextureId(int value, eRenderStateQueryId id)
{
    m_PatchSpecularTextureId[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getPatchSpecularTextureId__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
int cGraphicsMan::getPatchSpecularTextureId(eRenderStateQueryId id) const
{
    return m_PatchSpecularTextureId[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setSnowSparkleTextureId__12cGraphicsMani19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setSnowSparkleTextureId(int value, eRenderStateQueryId id)
{
    m_SnowSparkleTextureId[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getSnowSparkleTextureId__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
int cGraphicsMan::getSnowSparkleTextureId(eRenderStateQueryId id) const
{
    return m_SnowSparkleTextureId[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setRimTextureId__12cGraphicsMani19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setRimTextureId(int value, eRenderStateQueryId id)
{
    m_RimTextureId[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getRimTextureId__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
int cGraphicsMan::getRimTextureId(eRenderStateQueryId id) const
{
    return m_RimTextureId[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setisInNIS__12cGraphicsMani19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setisInNIS(int value, eRenderStateQueryId id)
{
    m_isInNIS[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getisInNIS__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
int cGraphicsMan::getisInNIS(eRenderStateQueryId id) const
{
    return m_isInNIS[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setSnowSparkleDensity__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setSnowSparkleDensity(float value, eRenderStateQueryId id)
{
    m_SnowSparkleDensity[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getSnowSparkleDensity__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getSnowSparkleDensity(eRenderStateQueryId id) const
{
    return m_SnowSparkleDensity[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setDrawDistance__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setDrawDistance(float value, eRenderStateQueryId id)
{
    m_DrawDistance[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getDrawDistance__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getDrawDistance(eRenderStateQueryId id) const
{
    return m_DrawDistance[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setFogDensity__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setFogDensity(float value, eRenderStateQueryId id)
{
    m_FogDensity[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getFogDensity__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getFogDensity(eRenderStateQueryId id) const
{
    return m_FogDensity[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setFogColourR__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setFogColourR(float value, eRenderStateQueryId id)
{
    m_FogColourR[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getFogColourR__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getFogColourR(eRenderStateQueryId id) const
{
    return m_FogColourR[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setFogColourG__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setFogColourG(float value, eRenderStateQueryId id)
{
    m_FogColourG[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getFogColourG__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getFogColourG(eRenderStateQueryId id) const
{
    return m_FogColourG[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setFogColourB__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setFogColourB(float value, eRenderStateQueryId id)
{
    m_FogColourB[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getFogColourB__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getFogColourB(eRenderStateQueryId id) const
{
    return m_FogColourB[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setFogNear__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setFogNear(float value, eRenderStateQueryId id)
{
    m_FogNear[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getFogNear__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getFogNear(eRenderStateQueryId id) const
{
    return m_FogNear[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setFogFar__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setFogFar(float value, eRenderStateQueryId id)
{
    m_FogFar[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getFogFar__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getFogFar(eRenderStateQueryId id) const
{
    return m_FogFar[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setScreenTintScaleR__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setScreenTintScaleR(float value, eRenderStateQueryId id)
{
    m_ScreenTintScaleR[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getScreenTintScaleR__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getScreenTintScaleR(eRenderStateQueryId id) const
{
    return m_ScreenTintScaleR[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setScreenTintScaleG__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setScreenTintScaleG(float value, eRenderStateQueryId id)
{
    m_ScreenTintScaleG[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getScreenTintScaleG__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getScreenTintScaleG(eRenderStateQueryId id) const
{
    return m_ScreenTintScaleG[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setScreenTintScaleB__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setScreenTintScaleB(float value, eRenderStateQueryId id)
{
    m_ScreenTintScaleB[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getScreenTintScaleB__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getScreenTintScaleB(eRenderStateQueryId id) const
{
    return m_ScreenTintScaleB[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setScreenTintOffsetR__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setScreenTintOffsetR(float value, eRenderStateQueryId id)
{
    m_ScreenTintOffsetR[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getScreenTintOffsetR__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getScreenTintOffsetR(eRenderStateQueryId id) const
{
    return m_ScreenTintOffsetR[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setScreenTintOffsetG__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setScreenTintOffsetG(float value, eRenderStateQueryId id)
{
    m_ScreenTintOffsetG[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getScreenTintOffsetG__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getScreenTintOffsetG(eRenderStateQueryId id) const
{
    return m_ScreenTintOffsetG[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", setScreenTintOffsetB__12cGraphicsManf19eRenderStateQueryId);
#ifdef SKIP_ASM
void cGraphicsMan::setScreenTintOffsetB(float value, eRenderStateQueryId id)
{
    m_ScreenTintOffsetB[id] = value;
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", getScreenTintOffsetB__C12cGraphicsMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cGraphicsMan::getScreenTintOffsetB(eRenderStateQueryId id) const
{
    return m_ScreenTintOffsetB[id];
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", GetTexel__12cGraphicsManUiff13eGMFilterMode);
#ifdef SKIP_ASM
// Not implemented here: always returns opaque magenta.
tARGB cGraphicsMan::GetTexel(unsigned int texture, float u, float v, eGMFilterMode filter)
{
    return tARGB(1.0f, 1.0f, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("inline/graphicsman_393FA8", RemoveScreenGrabTexture__12cGraphicsManR17tScreenGrabHandle);

INCLUDE_ASM("inline/graphicsman_393FA8", TakeScreenGrab__12cGraphicsManRC17tScreenGrabHandle);

INCLUDE_ASM("inline/graphicsman_393FA8", SetActiveDrawState__12cGraphicsManRC10sDrawState);

INCLUDE_ASM("inline/graphicsman_393FA8", ActiveDrawState__C12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", SetActiveTexture__12cGraphicsManiUi);

INCLUDE_ASM("inline/graphicsman_393FA8", SetDefaultDrawState__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", SetDrawState__12cGraphicsManRC10sDrawState);

INCLUDE_ASM("inline/graphicsman_393FA8", CurrentDrawState__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", CurrentDrawState__C12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", SetDepthMask__12cGraphicsMani);

INCLUDE_ASM("inline/graphicsman_393FA8", SetDrawLayer__12cGraphicsMani);

INCLUDE_ASM("inline/graphicsman_393FA8", SetConstantColour__12cGraphicsManG5tARGBi);

INCLUDE_ASM("inline/graphicsman_393FA8", func_00394418__12cGraphicsManG5tARGBi);

INCLUDE_ASM("inline/graphicsman_393FA8", SetBlendMode__12cGraphicsManiUi);

INCLUDE_ASM("inline/graphicsman_393FA8", SetAlphaSort__12cGraphicsManiUi);

INCLUDE_ASM("inline/graphicsman_393FA8", SetTextureClamp__12cGraphicsManiUi);

INCLUDE_ASM("inline/graphicsman_393FA8", SetAlphaSortKey__12cGraphicsManUi);

INCLUDE_ASM("inline/graphicsman_393FA8", GetDrawLayer__C12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", GetBlendMode__C12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", GetAlphaSort__C12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", GetAlphaSortKey__C12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", ClearProjTextures__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", AddProjectiveTexture__12cGraphicsManRC8t4VectorRC8t4MatrixT2fi);

INCLUDE_ASM("inline/graphicsman_393FA8", RenderLineStrip__12cGraphicsManiPcf);

INCLUDE_ASM("inline/graphicsman_393FA8", RenderBoardTrail__12cGraphicsManRC8t3VectorP15tColourUVVertexPUsiT3iT3i);

INCLUDE_ASM("inline/graphicsman_393FA8", RenderMultipleBoardTrails__12cGraphicsManP15BoardTrailInfoTi);

INCLUDE_ASM("inline/graphicsman_393FA8", RenderBoardWake__12cGraphicsManPP16tBoardWakeVertexiiiiff);

INCLUDE_ASM("inline/graphicsman_393FA8", SetShinyBoarder__12cGraphicsManb);

INCLUDE_ASM("inline/graphicsman_393FA8", GetNumTexRefs__C12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", GetTexRef__C12cGraphicsMani);

INCLUDE_ASM("inline/graphicsman_393FA8", DrawCharShadowModel__12cGraphicsManPC15tMdfModelHeaderPCcRC5tARGB);

INCLUDE_ASM("inline/graphicsman_393FA8", SectionLoaded__12cGraphicsManUi);

INCLUDE_ASM("inline/graphicsman_393FA8", InitGlobalBuffer__12cGraphicsManP13tGlobalBufferPC11tResourceID);

INCLUDE_ASM("inline/graphicsman_393FA8", PurgeGlobalBuffer__12cGraphicsManPC11tResourceID);

INCLUDE_ASM("inline/graphicsman_393FA8", InitGlobalRGBBuffer__12cGraphicsManP13tGlobalBufferPC11tResourceID);

INCLUDE_ASM("inline/graphicsman_393FA8", PurgeGlobalRGBBuffer__12cGraphicsManPC11tResourceID);

INCLUDE_ASM("inline/graphicsman_393FA8", PurgeMeshData__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", RemapModelMaterialId__12cGraphicsManP15tMdfModelHeaderPcT2i);

INCLUDE_ASM("inline/graphicsman_393FA8", ResolveCharModel__12cGraphicsManP15tMdfModelHeaderPcPiRiP17tMdfBlendedMatrixPf);

INCLUDE_ASM("inline/graphicsman_393FA8", InitCharModelPart__12cGraphicsManP15tMdfModelHeaderiP17tMdfBlendedMatrixPC8t4Matrix);

INCLUDE_ASM("inline/graphicsman_393FA8", GenerateBlendedMatrices__12cGraphicsManPC8t4MatrixPiPC17tMdfBlendedMatrixiP8t4Matrix);

INCLUDE_ASM("inline/graphicsman_393FA8", PurgeCharModel__12cGraphicsManP15tMdfModelHeader);

INCLUDE_ASM("inline/graphicsman_393FA8", PurgeCharModels__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", getCurrentFrameCount__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", UpdateFullScreenEffects__12cGraphicsMani);

INCLUDE_ASM("inline/graphicsman_393FA8", RenderFullScreenEffects__12cGraphicsMani);

INCLUDE_ASM("inline/graphicsman_393FA8", getGraphicsMan__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", SetSpecID__12cGraphicsMani);

INCLUDE_ASM("inline/graphicsman_393FA8", GetSpecID__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", SetCharSpecID__12cGraphicsManii);

INCLUDE_ASM("inline/graphicsman_393FA8", GetCharSpecID__12cGraphicsMani);

INCLUDE_ASM("inline/graphicsman_393FA8", SetPatchSpecID__12cGraphicsMani);

INCLUDE_ASM("inline/graphicsman_393FA8", GetPatchSpecID__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", SkipNextPageFlip__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", loadexecpurge__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", SetPixelTest__12cGraphicsManiiUi);

INCLUDE_ASM("inline/graphicsman_393FA8", SetTexture__12cGraphicsManiUi);

INCLUDE_ASM("inline/graphicsman_393FA8", PushDrawState__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", PopDrawState__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", DrawStateChanged__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", setEffectTexMap__12cGraphicsManii);

INCLUDE_ASM("inline/graphicsman_393FA8", getEffectTexMap__C12cGraphicsMani);

INCLUDE_ASM("inline/graphicsman_393FA8", getIntensity__12cGraphicsManfi);

INCLUDE_ASM("inline/graphicsman_393FA8", getIntensityInv__12cGraphicsManfi);

INCLUDE_RODATA("inline/graphicsman_393FA8", _vt$9cLightMan);

INCLUDE_RODATA("inline/graphicsman_393FA8", _vt$13cPS2BezierMan);

INCLUDE_RODATA("inline/graphicsman_393FA8", _vt$10cBezierMan);

INCLUDE_RODATA("inline/graphicsman_393FA8", _vt$11cGarbageMan);

INCLUDE_RODATA("inline/graphicsman_393FA8", _vt$12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", calcLightPowf__12cGraphicsManfi);

INCLUDE_ASM("inline/graphicsman_393FA8", adjustDistanceIntensity__12cGraphicsManff);

INCLUDE_RODATA("inline/graphicsman_393FA8", D_00493D50);

