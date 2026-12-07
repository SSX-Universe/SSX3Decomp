#ifndef RENDER_PLANTS_H
#define RENDER_PLANTS_H

#include "common.h"
#include "vector.h"

// The swaying plants. Only the settings used by decompiled code are declared (PSP names).
class cPlants {
public:
    static int& Enable() { return m_Enable; }
    // One of eight sway matrices, picked by the distance of pos from the origin in the xy plane (PSP name).
    static const t4Matrix& getDeformationMatrix(const t4Vector& pos);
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

// The eight sway matrices (see docs/unnamed_symbols.md).
extern t4Matrix D_00504D80[8];

#endif /* RENDER_PLANTS_H */
