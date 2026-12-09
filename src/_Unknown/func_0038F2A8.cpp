#include "common.h"
#include "render/plants.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_0038F2A8", getDeformationMatrix__7cPlantsRC8t4Vector);
#ifdef SKIP_ASM
const t4Matrix& cPlants::getDeformationMatrix(const t4Vector& pos)
{
    return m_meshDeformationMatrixList[(int)(m_PositionScale * EA::Math::fSqrt(pos.x * pos.x + pos.y * pos.y)) % 8];
}
#endif
