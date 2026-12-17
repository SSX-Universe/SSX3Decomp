// Out-of-line copies of the inlines in graphicsman.h (see docs/decomp_workflow.md, "Inline copies"): every function
// here is a .gnu.linkonce.t section in July 17. The real render/graphicsman.cpp is the code at 0x3691F8.
#ifdef SKIP_ASM
#pragma implementation "graphicsman.h"
#endif
#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/graphicsman.h"

INCLUDE_ASM("inline/graphicsman_393FA8", SetDTV__12cGraphicsManb);

INCLUDE_ASM("inline/graphicsman_393FA8", GetDTV__C12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", SetScreenOffset__12cGraphicsManii);

INCLUDE_ASM("inline/graphicsman_393FA8", GetScreenXOffset__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", GetScreenYOffset__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", SetAIUpdatesPerRender__12cGraphicsMani);

INCLUDE_ASM("inline/graphicsman_393FA8", IsRenderReady__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", IsRenderIdle__12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", SetNumViews__12cGraphicsMani);

INCLUDE_ASM("inline/graphicsman_393FA8", GetNumViews__C12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", SetViewIndex__12cGraphicsMani);

INCLUDE_ASM("inline/graphicsman_393FA8", GetViewIndex__C12cGraphicsMan);

INCLUDE_ASM("inline/graphicsman_393FA8", setSpecularTextureId__12cGraphicsMani19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getSpecularTextureId__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setPatchSpecularTextureId__12cGraphicsMani19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getPatchSpecularTextureId__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setSnowSparkleTextureId__12cGraphicsMani19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getSnowSparkleTextureId__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setRimTextureId__12cGraphicsMani19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getRimTextureId__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setisInNIS__12cGraphicsMani19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getisInNIS__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setSnowSparkleDensity__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getSnowSparkleDensity__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setDrawDistance__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getDrawDistance__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setFogDensity__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getFogDensity__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setFogColourR__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getFogColourR__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setFogColourG__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getFogColourG__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setFogColourB__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getFogColourB__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setFogNear__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getFogNear__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setFogFar__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getFogFar__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setScreenTintScaleR__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getScreenTintScaleR__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setScreenTintScaleG__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getScreenTintScaleG__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setScreenTintScaleB__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getScreenTintScaleB__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setScreenTintOffsetR__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getScreenTintOffsetR__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setScreenTintOffsetG__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getScreenTintOffsetG__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", setScreenTintOffsetB__12cGraphicsManf19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", getScreenTintOffsetB__C12cGraphicsMan19eRenderStateQueryId);

INCLUDE_ASM("inline/graphicsman_393FA8", GetTexel__12cGraphicsManUiff13eGMFilterMode);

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

INCLUDE_ASM("inline/graphicsman_393FA8", GetConstantColour__12cGraphicsManG5tARGBi);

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

