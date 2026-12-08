// Out-of-line copies of the inlines in ps2bezierman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/bezierman_394B78.
#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("inline/ps2bezierman_394BC0", SetNearLOD__13cPS2BezierManf);
#ifdef SKIP_ASM
void cPS2BezierMan::SetNearLOD(float lod)
{
    mNearLODcm = lod;
}
#endif

INCLUDE_ASM("inline/ps2bezierman_394BC0", SetFarLOD__13cPS2BezierManf);
#ifdef SKIP_ASM
void cPS2BezierMan::SetFarLOD(float lod)
{
    mFarLODcm = lod;
}
#endif

INCLUDE_ASM("inline/ps2bezierman_394BC0", GetNearLOD__13cPS2BezierMan);
#ifdef SKIP_ASM
float cPS2BezierMan::GetNearLOD()
{
    return mNearLODcm;
}
#endif

INCLUDE_ASM("inline/ps2bezierman_394BC0", GetFarLOD__13cPS2BezierMan);
#ifdef SKIP_ASM
float cPS2BezierMan::GetFarLOD()
{
    return mFarLODcm;
}
#endif

INCLUDE_ASM("inline/ps2bezierman_394BC0", SetLmapStart__13cPS2BezierMani);
#ifdef SKIP_ASM
void cPS2BezierMan::SetLmapStart(int start)
{
    mLmapStart = start;
}
#endif

INCLUDE_ASM("inline/ps2bezierman_394BC0", EnableWireMode__13cPS2BezierManb);
#ifdef SKIP_ASM
void cPS2BezierMan::EnableWireMode(bool enable)
{
    mWireModeEnabled = enable;
}
#endif

INCLUDE_ASM("inline/ps2bezierman_394BC0", EnableLightMaps__13cPS2BezierManb);
#ifdef SKIP_ASM
void cPS2BezierMan::EnableLightMaps(bool enable)
{
    mLightMapsEnabled = enable;
}
#endif

INCLUDE_ASM("inline/ps2bezierman_394BC0", EnableShadows__13cPS2BezierManb);
#ifdef SKIP_ASM
void cPS2BezierMan::EnableShadows(bool enable)
{
    mShadowsEnabled = enable;
}
#endif

INCLUDE_ASM("inline/ps2bezierman_394BC0", IsWireModeEnabled__13cPS2BezierMan);
#ifdef SKIP_ASM
bool cPS2BezierMan::IsWireModeEnabled()
{
    return mWireModeEnabled;
}
#endif

INCLUDE_ASM("inline/ps2bezierman_394BC0", IsLightMapsEnabled__13cPS2BezierMan);
#ifdef SKIP_ASM
bool cPS2BezierMan::IsLightMapsEnabled()
{
    return mLightMapsEnabled;
}
#endif

INCLUDE_ASM("inline/ps2bezierman_394BC0", IsShadowsEnabled__13cPS2BezierMan);
#ifdef SKIP_ASM
bool cPS2BezierMan::IsShadowsEnabled()
{
    return mShadowsEnabled;
}
#endif

INCLUDE_ASM("inline/ps2bezierman_394BC0", GetVifCache__13cPS2BezierManii);
#ifdef SKIP_ASM
tUnknownVifCacheEntry* cPS2BezierMan::GetVifCache(int entry, int buffer)
{
    return &VifCache[buffer][entry];
}
#endif

INCLUDE_ASM("inline/ps2bezierman_394BC0", GetBezST__13cPS2BezierMan);

INCLUDE_ASM("inline/ps2bezierman_394BC0", GetBezdST__13cPS2BezierMan);
