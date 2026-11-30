#ifdef SKIP_ASM
#pragma implementation "paddevice.h"
#endif

#include "common.h"
#include "input/padcache.h"
#include "input/ps2pad.h"
#include "bx/memman.h"
#include "libpad.h"
#include "string.h"

INCLUDE_ASM("input/ps2pad", clearAllVibrations__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::clearAllVibrations()
{
    for (int i = 0; i < numActuators(); i++) {
        setActuator(i, 0.0f);
    }
}
#endif

INCLUDE_ASM("input/ps2pad", func_00326D60__FPP10cPadDevicei);
#ifdef SKIP_ASM
int func_00326D60(cPadDevice** devices, int maxDevices)
{
    const int numDevices = maxDevices < 3 ? maxDevices : 2;

    for (int i = 0; i < numDevices; i++) {
        devices[i] = new ("PS2Pad", 0x4000000, 0) cPS2PadDevice(i, 0);
    }
    return numDevices;
}
#endif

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
#ifdef SKIP_ASM
cPS2PadDevice::~cPS2PadDevice()
{
    func_003FF8F0(Port, Slot);
}
#endif

INCLUDE_ASM("input/ps2pad", sampleButtons__13cPS2PadDevicePfi);

INCLUDE_ASM("input/ps2pad", numActuators__13cPS2PadDevice);
#ifdef SKIP_ASM
int cPS2PadDevice::numActuators()
{
    return 2;
}
#endif

INCLUDE_ASM("input/ps2pad", setActuator__13cPS2PadDeviceif);
#ifdef SKIP_ASM
// 89.69%: retail keeps one more copy of the large motor's strength (see docs/problematic_functions.md).
inline int bracketSpeed(int lo, int x, int hi)
{
    return x < lo ? lo : x <? hi;
}

inline int motorSpeed(float strength)
{
    if (strength != 0.0f) {
        return bracketSpeed(50, static_cast<int>(strength * 205.0f + 50.0f), 255);
    } else {
        return 0;
    }
}

void cPS2PadDevice::setActuator(int actuator, float strength)
{
    if (actuator == 1) {
        SmallMotor = strength != 0.0f ? 1 : 0;
    } else {
        LargeMotor = motorSpeed(strength);
    }
}
#endif

INCLUDE_ASM("input/ps2pad", _$_10cPadDevice);
#ifdef SKIP_ASM
// cPadDevice::~cPadDevice(), emitted here by the pragma from its inline in paddevice.h.
#endif

INCLUDE_RODATA("input/ps2pad", _vt$13cPS2PadDevice);

INCLUDE_RODATA("input/ps2pad", _vt$10cPadDevice);

