#include "common.h"
#include "render/lightman.h"
#include "eamath.h"
#include "render/ps2lightman.h"
#include "world/chunkresolve.h"
#include "bx/memman.h"

INCLUDE_ASM("render/ps2lightman", construct__9cLightMan);
#ifdef SKIP_ASM
cLightMan* cLightMan::construct()
{
    return new ("LightMan", 0, 0) cPS2LightMan;
}
#endif

INCLUDE_RODATA("render/ps2lightman", D_00492EE0);

INCLUDE_ASM("render/ps2lightman", func_0038DC20__Fv);
#ifdef SKIP_ASM
void func_0038DC20() {}
#endif

INCLUDE_ASM("render/ps2lightman", resetHandles__FPUi);
#ifdef SKIP_ASM
// Sets four words to -1 (an unnamed 16-byte record's reset).
void resetHandles(unsigned int* words)
{
    words[0] = 0xFFFFFFFF;
    words[1] = 0xFFFFFFFF;
    words[2] = 0xFFFFFFFF;
    words[3] = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("render/ps2lightman", func_0038DC48__Fv);
#ifdef SKIP_ASM
void func_0038DC48() {}
#endif

INCLUDE_ASM("render/ps2lightman", CreateAmbient__10cLightInstRC5tARGBf);
#ifdef SKIP_ASM
void cLightInst::CreateAmbient(const tARGB& colour, float intensity)
{
}
#endif

INCLUDE_ASM("render/ps2lightman", CreateDirectional__10cLightInstRC5tARGBRC8t3Vectorf);
#ifdef SKIP_ASM
void cLightInst::CreateDirectional(const tARGB& colour, const t3Vector& direction, float intensity)
{
}
#endif

INCLUDE_ASM("render/ps2lightman", CreatePoint__10cLightInstRC5tARGBRC8t3Vectorfi);
#ifdef SKIP_ASM
void cLightInst::CreatePoint(const tARGB& colour, const t3Vector& position, float radius, int flags)
{
}
#endif

INCLUDE_ASM("render/ps2lightman", CreateSpot__10cLightInstRC5tARGBRC8t3VectorT2ffif);
#ifdef SKIP_ASM
void cLightInst::CreateSpot(const tARGB& colour, const t3Vector& position, const t3Vector& direction,
                            float innerAngle, float outerAngle, int flags, float radius)
{
}
#endif

INCLUDE_ASM("render/ps2lightman", CreateLights__12cPS2LightManP12tLightRecordii);
#ifdef SKIP_ASM
// Fills the light slots from first on with the records' lights (the light slot keeps its record).
void cPS2LightMan::CreateLights(tLightRecord* lights, int count, int first)
{
    int i;
    for (i = 0; i < count; i++) {
        cLightInst* light = GetLightObj(first + i);
        light->Unknown0 = reinterpret_cast<int>(&lights[i]);
        tARGB colour(1.0f, lights[i].m_fvColor.x, lights[i].m_fvColor.y, lights[i].m_fvColor.z);
        switch (lights[i].m_eLightType) {
        case eNEWLight_Directional: {
            t3Vector direction = !lights[i].m_fvDirection;
            light->CreateDirectional(colour, direction, lights[i].m_fIntensity);
            break;
        }
        case eNEWLight_Point:
            light->CreatePoint(colour, lights[i].m_fvWorldPos, lights[i].m_fIntensity, lights[i].m_cDecayRate);
            break;
        case eNEWLight_Spot: {
            const t3Vector& position = lights[i].m_fvWorldPos;
            t3Vector direction = !lights[i].m_fvDirection;
            light->CreateSpot(colour, position, direction, EA::Math::fACos(lights[i].Unknown5C),
                              lights[i].m_fIntensity, lights[i].m_cDecayRate, lights[i].m_cDropOff);
            break;
        }
        case eNEWLight_Ambient:
            light->CreateAmbient(colour, lights[i].m_fIntensity);
            break;
        }
    }
}
#endif

INCLUDE_ASM("render/ps2lightman", CreateAmbient__12cPS2LightManiRC5tARGBf);
#ifdef SKIP_ASM
void cPS2LightMan::CreateAmbient(int index, const tARGB& colour, float intensity)
{
    GetLightObj(index)->CreateAmbient(colour, intensity);
}
#endif

INCLUDE_ASM("render/ps2lightman", CreateDirectional__12cPS2LightManiRC5tARGBRC8t3Vectorf);
#ifdef SKIP_ASM
void cPS2LightMan::CreateDirectional(int index, const tARGB& colour, const t3Vector& direction, float intensity)
{
    GetLightObj(index)->CreateDirectional(colour, direction, intensity);
}
#endif

INCLUDE_ASM("render/ps2lightman", CreatePoint__12cPS2LightManiRC5tARGBRC8t3Vectorfi);
#ifdef SKIP_ASM
void cPS2LightMan::CreatePoint(int index, const tARGB& colour, const t3Vector& position, float radius, int flags)
{
    GetLightObj(index)->CreatePoint(colour, position, radius, flags);
}
#endif

INCLUDE_ASM("render/ps2lightman", CreateSpot__12cPS2LightManiRC5tARGBRC8t3VectorT3ffif);
#ifdef SKIP_ASM
void cPS2LightMan::CreateSpot(int index, const tARGB& colour, const t3Vector& position, const t3Vector& direction,
                              float innerAngle, float outerAngle, int flags, float radius)
{
    GetLightObj(index)->CreateSpot(colour, position, direction, innerAngle, outerAngle, flags, radius);
}
#endif
