#ifndef RENDER_SNOWFALLTOGGLES_H
#define RENDER_SNOWFALLTOGGLES_H

#include "common.h"
#include "argb.h"

// The snowfall's debug settings (PSP names).
class cSnowfallToggles {
public:
    static int m_EnableTest;
    static float m_TestSnowIntensity;
    static float m_TestWindIntensity;
    static float m_TestFlakeSize;
    static float m_TestWindRotation;
    static float m_TestSnowFlurries;
    static float m_SnowGravityMultiplier;
    static float m_SnowFluffItensity;
    static float m_SnowFluffWindIntensity;
    static tARGB m_SnowFlakeColour;
    static tARGB m_SnowFluffColour;
    static int m_TestAdditive;
};

#endif /* RENDER_SNOWFALLTOGGLES_H */
