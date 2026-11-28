#include "common.h"
#include "fe/fereal.h"

INCLUDE_ASM("_Unknown/cRealFE_getConnMan", getConnMan__7cRealFE);
#ifdef SKIP_ASM
tUnknownConnMan* cRealFE::getConnMan()
{
    return &ConnMan;
}
#endif
