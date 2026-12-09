#include "common.h"

INCLUDE_ASM("_Unknown/func_002F7A50", func_002F7A50__Fv);
#ifdef SKIP_ASM
#include "vector.h"

// Returns the identity matrix (no caller in retail).
const t4Matrix* func_002F7A50()
{
    return &t4Matrix::Identity;
}
#endif
