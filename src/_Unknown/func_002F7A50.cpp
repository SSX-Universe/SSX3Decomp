#include "common.h"

INCLUDE_ASM("_Unknown/func_002F7A50", getIdentityMatrix__Fv);
#ifdef SKIP_ASM
#include "vector.h"

// Returns the identity matrix (no caller in retail).
const t4Matrix* getIdentityMatrix()
{
    return &t4Matrix::Identity;
}
#endif
