#include "common.h"
#include "be/beintoption.h"

INCLUDE_ASM("_Unknown/func_0015C200", setOptionActive__18cBEOptionInterfaceb);
#ifdef SKIP_ASM
void cBEOptionInterface::setOptionActive(bool value)
{
    instance->bIsActive = value;
}
#endif
