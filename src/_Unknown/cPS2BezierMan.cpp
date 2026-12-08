#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/cPS2BezierMan", SetNearLOD__13cPS2BezierManf);
#ifdef SKIP_ASM
void cPS2BezierMan::SetNearLOD(float lod)
{
    mNearLODcm = lod;
}
#endif

INCLUDE_ASM("_Unknown/cPS2BezierMan", SetFarLOD__13cPS2BezierManf);
#ifdef SKIP_ASM
void cPS2BezierMan::SetFarLOD(float lod)
{
    mFarLODcm = lod;
}
#endif

INCLUDE_ASM("_Unknown/cPS2BezierMan", GetNearLOD__13cPS2BezierMan);
#ifdef SKIP_ASM
float cPS2BezierMan::GetNearLOD()
{
    return mNearLODcm;
}
#endif

INCLUDE_ASM("_Unknown/cPS2BezierMan", GetFarLOD__13cPS2BezierMan);
#ifdef SKIP_ASM
float cPS2BezierMan::GetFarLOD()
{
    return mFarLODcm;
}
#endif

INCLUDE_ASM("_Unknown/cPS2BezierMan", SetLmapStart__13cPS2BezierMani);
#ifdef SKIP_ASM
void cPS2BezierMan::SetLmapStart(int start)
{
    mLmapStart = start;
}
#endif

INCLUDE_ASM("_Unknown/cPS2BezierMan", EnableWireMode__13cPS2BezierManb);
#ifdef SKIP_ASM
void cPS2BezierMan::EnableWireMode(bool enable)
{
    mWireModeEnabled = enable;
}
#endif

INCLUDE_ASM("_Unknown/cPS2BezierMan", EnableLightMaps__13cPS2BezierManb);
#ifdef SKIP_ASM
void cPS2BezierMan::EnableLightMaps(bool enable)
{
    mLightMapsEnabled = enable;
}
#endif

INCLUDE_ASM("_Unknown/cPS2BezierMan", EnableShadows__13cPS2BezierManb);
#ifdef SKIP_ASM
void cPS2BezierMan::EnableShadows(bool enable)
{
    mShadowsEnabled = enable;
}
#endif

INCLUDE_ASM("_Unknown/cPS2BezierMan", IsWireModeEnabled__13cPS2BezierMan);
#ifdef SKIP_ASM
bool cPS2BezierMan::IsWireModeEnabled()
{
    return mWireModeEnabled;
}
#endif

INCLUDE_ASM("_Unknown/cPS2BezierMan", IsLightMapsEnabled__13cPS2BezierMan);
#ifdef SKIP_ASM
bool cPS2BezierMan::IsLightMapsEnabled()
{
    return mLightMapsEnabled;
}
#endif

INCLUDE_ASM("_Unknown/cPS2BezierMan", IsShadowsEnabled__13cPS2BezierMan);
#ifdef SKIP_ASM
bool cPS2BezierMan::IsShadowsEnabled()
{
    return mShadowsEnabled;
}
#endif

INCLUDE_ASM("_Unknown/cPS2BezierMan", GetVifCache__13cPS2BezierManii);
#ifdef SKIP_ASM
tUnknownVifCacheEntry* cPS2BezierMan::GetVifCache(int entry, int buffer)
{
    return &VifCache[buffer][entry];
}
#endif
