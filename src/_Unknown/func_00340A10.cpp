#include "common.h"
#include "intersect/worldinttypes.h"

INCLUDE_ASM("_Unknown/func_00340A10", GetIdealParam__C10cWorldLine);
#ifdef SKIP_ASM
float cWorldLine::GetIdealParam() const
{
    return idealParam;
}
#endif
