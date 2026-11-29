#include "common.h"
#include "input/ps2pad.h"
#include "string.h"

INCLUDE_ASM("input/ps2pad", func_00326D60__FPP10cPadDevicei);

INCLUDE_ASM("input/ps2pad", __13cPS2PadDeviceii);
#ifdef SKIP_ASM
cPS2PadDevice::cPS2PadDevice(int port, int slot)
{
    Port = port;
    Slot = slot;
    memset(Unknown0C, 0, sizeof(Unknown0C));
    Unknown54 = 0;
    Unknown58 = 0;
    Unknown50 = 0;
    Unknown5C = 0;
    Unknown48 = 0;
    Unknown4C = 0;
}
#endif

INCLUDE_ASM("input/ps2pad", _$_13cPS2PadDevice);

INCLUDE_ASM("input/ps2pad", sampleButtons__13cPS2PadDevicePfi);

INCLUDE_ASM("input/ps2pad", numActuators__13cPS2PadDevice);
#ifdef SKIP_ASM
int cPS2PadDevice::numActuators()
{
    return 2;
}
#endif

INCLUDE_ASM("input/ps2pad", setActuator__13cPS2PadDeviceif);

INCLUDE_ASM("input/ps2pad", func_003277D0);

INCLUDE_RODATA("input/ps2pad", _vt$13cPS2PadDevice);

INCLUDE_RODATA("input/ps2pad", D_0048E4B8);

