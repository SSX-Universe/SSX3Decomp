#include "common.h"
#include "input/padcache.h"

INCLUDE_ASM("_Unknown/cPadDevice_clearAllVibrations", clearAllVibrations__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::clearAllVibrations()
{
    for (int i = 0; i < numActuators(); i++) {
        setActuator(i, 0.0f);
    }
}
#endif
