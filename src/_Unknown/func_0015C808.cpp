#include "common.h"
#include "be/beintaggression.h"

INCLUDE_ASM("_Unknown/func_0015C808", setAggressionActive__22cBEAggressionInterfaceb);
#ifdef SKIP_ASM
void cBEAggressionInterface::setAggressionActive(bool value)
{
    instance->bIsActive = value;
}
#endif
