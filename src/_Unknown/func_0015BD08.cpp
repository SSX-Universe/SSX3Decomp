#include "common.h"
#include "be/beintmission.h"

INCLUDE_ASM("_Unknown/func_0015BD08", setMissionActive__19cBEMissionInterfaceb);
#ifdef SKIP_ASM
void cBEMissionInterface::setMissionActive(bool value)
{
    instance->bIsActive = value;
}
#endif
