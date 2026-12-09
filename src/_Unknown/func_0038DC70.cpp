#include "common.h"
#include "eamath.h"
#include "render/ps2lightman.h"
#include "world/chunkresolve.h"

INCLUDE_ASM("_Unknown/func_0038DC70", CreateLights__12cPS2LightManP12tLightRecordii);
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
