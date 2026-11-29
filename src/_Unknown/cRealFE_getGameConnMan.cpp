#include "common.h"
#include "fe/fereal.h"

INCLUDE_ASM("_Unknown/cRealFE_getGameConnMan", getGameConnMan__7cRealFE);

#ifdef SKIP_ASM
cGameConnMan* cRealFE::getGameConnMan()
{
    return reinterpret_cast<cGameConnMan*>(UnknownB5ABC);
}
#endif
