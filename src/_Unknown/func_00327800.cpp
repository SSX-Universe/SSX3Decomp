#include "common.h"
#include "input/paddevice.h"

INCLUDE_ASM("_Unknown/func_00327800", numActuators__10cPadDevice);
#ifdef SKIP_ASM
// The base pad has no actuators.
int cPadDevice::numActuators()
{
    return 0;
}
#endif
