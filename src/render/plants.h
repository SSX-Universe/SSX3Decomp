#ifndef RENDER_PLANTS_H
#define RENDER_PLANTS_H

#include "common.h"

// The swaying plants. Only the settings used by decompiled code are declared (PSP names).
class cPlants {
public:
    static int& Enable() { return m_Enable; }
    static int m_Enable;
    static float m_SwayAmplitude;
    static float m_SwayOffset;
    static float m_BranchAmplitude;
    static float m_RotationAmplitude;
    static float m_PositionScale;
    static int m_SwayFrequency;
    static float m_RotationFrequency;
    static float m_BranchFrequency;
    static float m_BranchFrequency2;
    static float m_SwayDirection;
    static float m_BranchDirection;
};

#endif /* RENDER_PLANTS_H */
