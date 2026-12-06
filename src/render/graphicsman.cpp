#include "common.h"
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

