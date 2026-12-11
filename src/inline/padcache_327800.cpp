#include "common.h"
#include "input/paddevice.h"

INCLUDE_ASM("inline/padcache_327800", numActuators__10cPadDevice);
#ifdef SKIP_ASM
// The base pad has no actuators.
int cPadDevice::numActuators()
{
    return 0;
}
#endif

#include "input/paddevice.h"

INCLUDE_ASM("inline/padcache_327800", setActuator__10cPadDeviceif);
#ifdef SKIP_ASM
void cPadDevice::setActuator(int actuator, float strength) {}
#endif
