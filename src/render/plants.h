#ifndef RENDER_PLANTS_H
#define RENDER_PLANTS_H

// Inline methods have out-of-line copies in src/inline units (#pragma implementation).
#pragma interface

#include "common.h"
#include "render/visualeffect.h"
#include "vector.h"

// The swaying plants. Only the settings used by decompiled code are declared (PSP names).
class cPlants : public cVisualEffect {
public:
    // Static accessors, in member order (their out-of-line copies are in src/inline units).
    static int& Enable() { return m_Enable; }
    static float& SwayAmplitude() { return m_SwayAmplitude; }
    static float& SwayOffset() { return m_SwayOffset; }
    static float& BranchAmplitude() { return m_BranchAmplitude; }
    static float& RotationAmplitude() { return m_RotationAmplitude; }
    static float& PositionScale() { return m_PositionScale; }
    static int& SwayFrequency() { return m_SwayFrequency; }
    static float& RotationFrequency() { return m_RotationFrequency; }
    static float& BranchFrequency() { return m_BranchFrequency; }
    static float& BranchFrequency2() { return m_BranchFrequency2; }
    static float& SwayDirection() { return m_SwayDirection; }
    static float& BranchDirection() { return m_BranchDirection; }
    virtual void update(); // rebuilds the sway matrices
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
    static t4Matrix m_meshDeformationMatrixList[8]; // the sway matrices getDeformationMatrix picks from
};

#endif /* RENDER_PLANTS_H */
