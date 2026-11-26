#include "common.h"
#include "visualfx/renderstateman.h"
#include "visualfx/worldlightman.h"

INCLUDE_ASM("visualfx/worldlightman", __14cWorldLightManP7cBXNash);

INCLUDE_ASM("visualfx/worldlightman", _$_14cWorldLightMan);
#ifdef SKIP_ASM
cWorldLightMan::~cWorldLightMan()
{
    delete m_pWPQuery;
    purgeLightCache();
}
#endif

INCLUDE_ASM("visualfx/worldlightman", initLightCache__14cWorldLightMan);

INCLUDE_ASM("visualfx/worldlightman", purgeLightCache__14cWorldLightMan);
#ifdef SKIP_ASM
void cWorldLightMan::purgeLightCache()
{
    for (unsigned int i = 0; i < 8; i++)
    {
        delete OverlapNodeList[i].pOverlapList;
    }
}
#endif

INCLUDE_ASM("visualfx/worldlightman", func_002F5400);

INCLUDE_ASM("visualfx/worldlightman", flushOverlapCache__14cWorldLightMan);
#ifdef SKIP_ASM
void cWorldLightMan::flushOverlapCache()
{
    for (unsigned int i = 0; i < 8; i++)
    {
        OverlapNodeList[i].RID = 0xFFFFFFFF;
    }
}
#endif

INCLUDE_ASM("visualfx/worldlightman", func_002F59D0);

INCLUDE_ASM("visualfx/worldlightman", func_002F5A70);

INCLUDE_ASM("visualfx/worldlightman", func_002F5AF0);

INCLUDE_ASM("visualfx/worldlightman", IntersectLights__14cWorldLightManRC8t4VectorP12cOverlapListPP12tLightRecordi);

INCLUDE_ASM("visualfx/worldlightman", GetIntensity__14cWorldLightManRC8t4VectorRC12tLightRecord);

INCLUDE_ASM("visualfx/worldlightman", CalcLightDist__14cWorldLightManPC8t4VectorPC12tLightRecordPfN23);

