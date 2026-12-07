#include "common.h"
#include "render/graphicsman.h"
#include "render/plants.h"

INCLUDE_ASM("_Unknown/func_0036A2C0", DeformMeshMatrix__12cGraphicsManR8t4Matrix);
#ifdef SKIP_ASM
void cGraphicsMan::DeformMeshMatrix(t4Matrix& matrix)
{
    if (m_isInNIS[eRSCamera0]) {
        matrix = cPlants::getDeformationMatrix(matrix.getOffset()) * matrix;
    }
}
#endif
