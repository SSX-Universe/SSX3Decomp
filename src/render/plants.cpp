#include "common.h"
#include "render/plants.h"
#include "render/graphicsman.h"
#include "eamath.h"

INCLUDE_ASM("render/plants", update__7cPlants);
#ifdef SKIP_ASM
// Turns the matrix by angle about axis, after its own transform (no PS2 source name).
static inline void rotate(t4Matrix& matrix, const t4Vector& axis, float angle)
{
    t4Matrix rotation;
    rotation.setRotation(axis, angle);
    matrix *= rotation;
}

// Rebuilds the eight sway matrices from the settings and the frame count. Matrix i leans towards SwayDirection with
// height, then turns about z and rises towards BranchDirection.
void cPlants::update()
{
    float time = D_004A5B80->getCurrentFrameCount();
    for (int i = 0; i < 8; i++) {
        float phase = i * 0.125f;
        float sway = m_SwayAmplitude * EA::Math::fSin(phase + time * m_SwayFrequency * (1.0f / 600.0f)) + m_SwayOffset;
        float branchPhase = EA::Math::fSin(phase + time * m_BranchFrequency * (1.0f / 600.0f));
        float rise = m_BranchAmplitude * EA::Math::fSin(phase * m_BranchFrequency2 * (1.0f / 600.0f) + branchPhase);
        float angle = m_RotationAmplitude * EA::Math::fSin(phase + time * m_RotationFrequency * (1.0f / 600.0f));

        t4Matrix branch = t4Matrix::Identity;
        rotate(branch, t4Vector::ZAxis, angle);

        t4Matrix& mat = m_meshDeformationMatrixList[i];
        mat = t4Matrix::Identity;
        mat.Unknown00[2][0] += EA::Math::fSin(m_SwayDirection * 0.017453294f) * sway;
        mat.Unknown00[2][1] += EA::Math::fCos(m_SwayDirection * 0.017453294f) * sway;
        branch.Unknown00[0][2] += rise * EA::Math::fSin(m_BranchDirection * 0.017453294f);
        branch.Unknown00[1][2] += rise * EA::Math::fCos(m_BranchDirection * 0.017453294f);
        mat = branch * mat;
    }
}
#endif

INCLUDE_ASM("render/plants", getDeformationMatrix__7cPlantsRC8t4Vector);
#ifdef SKIP_ASM
const t4Matrix& cPlants::getDeformationMatrix(const t4Vector& pos)
{
    return m_meshDeformationMatrixList[(int)(m_PositionScale * EA::Math::fSqrt(pos.x * pos.x + pos.y * pos.y)) % 8];
}
#endif
