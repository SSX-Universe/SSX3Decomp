#include "common.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/func_0015BC60", setNewRaceActive__19cBENewRaceInterfaceb);
#ifdef SKIP_ASM
void cBENewRaceInterface::setNewRaceActive(bool value)
{
    instance->bIsActive = value;
}
#endif
