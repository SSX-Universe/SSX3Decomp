#include "common.h"
#include "render/graphicsman.h"

INCLUDE_ASM("_Unknown/func_00393FB0", GetDTV__C12cGraphicsMan);
#ifdef SKIP_ASM
// The base graphics manager has no DTV mode (PSP name).
bool cGraphicsMan::GetDTV() const
{
    return false;
}
#endif
