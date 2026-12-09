#include "common.h"
#include "vector.h"

INCLUDE_ASM("_Unknown/func_0038E0A8", func_0038E0A8);
#ifdef SKIP_ASM
// Transforms a 2D point by the matrix, rows 0 and 1 for the axes and row 2 for the offset; z is 0, w is 1
// (unnamed; the extern C name returns the vector through a hidden pointer).
extern "C" t4Vector func_0038E0A8(const t2Vector* point, const t3Matrix* m)
{
    float x = point->x;
    float y = point->y;
    t4Vector result;
    result.x = (*m)[0][0] * x + (*m)[1][0] * y + (*m)[2][0];
    result.y = (*m)[0][1] * x + (*m)[1][1] * y + (*m)[2][1];
    result.z = 0.0f;
    result.w = 1.0f;
    return result;
}
#endif
