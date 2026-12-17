#include "common.h"
#include "render/plants.h"
#include "render/graphicsman.h"
#include "eamath.h"

// .sdata: the sway tunables (PSP names and order)
int cPlants::m_Enable = 1;
float cPlants::m_SwayAmplitude = 0.035f;
float cPlants::m_SwayOffset = 0.0f;
float cPlants::m_BranchAmplitude = 0.1f;
float cPlants::m_RotationAmplitude = 0.12f;
float cPlants::m_PositionScale = 50.0f;
int cPlants::m_SwayFrequency = 10;
float cPlants::m_RotationFrequency = 2.8f;
float cPlants::m_BranchFrequency = 12.0f;
float cPlants::m_BranchFrequency2 = 5.0f;
float cPlants::m_SwayDirection = 0.0f;
float cPlants::m_BranchDirection = 0.0f;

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
    float currentframecount = GrMan->getCurrentFrameCount();
    for (int i = 0; i < 8; i++) {
        float phase = i * 0.125f;
        float sway = m_SwayAmplitude * EA::Math::fSin(phase + currentframecount * m_SwayFrequency * (1.0f / 600.0f)) + m_SwayOffset;
        float branchPhase = EA::Math::fSin(phase + currentframecount * m_BranchFrequency * (1.0f / 600.0f));
        float rise = m_BranchAmplitude * EA::Math::fSin(phase * m_BranchFrequency2 * (1.0f / 600.0f) + branchPhase);
        float angle = m_RotationAmplitude * EA::Math::fSin(phase + currentframecount * m_RotationFrequency * (1.0f / 600.0f));

        t4Matrix branch = t4Matrix::Identity;
        rotate(branch, t4Vector::ZAxis, angle);

        t4Matrix& mat = m_meshDeformationMatrixList[i];
        mat = t4Matrix::Identity;
        mat.Matrix.M[2][0] += EA::Math::fSin(m_SwayDirection * 0.017453294f) * sway;
        mat.Matrix.M[2][1] += EA::Math::fCos(m_SwayDirection * 0.017453294f) * sway;
        branch.Matrix.M[0][2] += rise * EA::Math::fSin(m_BranchDirection * 0.017453294f);
        branch.Matrix.M[1][2] += rise * EA::Math::fCos(m_BranchDirection * 0.017453294f);
        mat = branch * mat;
    }
}
#endif

INCLUDE_ASM("render/plants", getDeformationMatrix__7cPlantsRC8t4Vector);
#ifdef SKIP_ASM
const t4Matrix& cPlants::getDeformationMatrix(const t4Vector& pos)
{
    return m_meshDeformationMatrixList[(int)(m_PositionScale * EA::Math::fSqrt(pos.Vector.X * pos.Vector.X + pos.Vector.Y * pos.Vector.Y)) % 8];
}
#endif
