#include "common.h"
#include "be/beintmission.h"

INCLUDE_ASM("_Unknown/func_0015BCD0", purgeInterface__19cBEMissionInterface);
#ifdef SKIP_ASM
void cBEMissionInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif
