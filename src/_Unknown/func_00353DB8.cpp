#include "common.h"
#include "object/spring.h"

INCLUDE_ASM("_Unknown/func_00353DB8", _$_7cSpring);
#ifdef SKIP_ASM
cSpring::~cSpring()
{
    delete[] Nodes;
}
#endif
