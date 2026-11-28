#include "common.h"
#include "object/railmodifier.h"

INCLUDE_ASM("_Unknown/func_00360D40", _$_9cRailLink);
#ifdef SKIP_ASM
cRailLink::~cRailLink()
{
    unlink();
}
#endif
