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
#ifdef SKIP_ASM
// Steps the pad's setup state machine once, then (once ready) reads the pad: 4 system buttons, 12 face and
// direction buttons (digital, or pressure-sensitive once that mode is on) and 4 analog sticks split into 8 half
// axes. Returns how many values it wrote (24), or 0 when nothing was read. Also sends changed motor speeds.
int cPS2PadDevice::sampleButtons(float* buttons, int maxButtons)
{
    static unsigned char actAlign[6] = {0, 1, 0xFF, 0xFF, 0xFF, 0xFF};
    unsigned char data[32];
    int read = 0;
    int count;
    if (Unknown48 == 0) {
        int result = func_003FF708(Port, Slot, Unknown80);
        if (result == 1) {
            Unknown48 = result;
            Unknown50 = 0;
            SmallMotor = 0;
            Unknown34 = -1;
            LargeMotor = 0;
            Unknown3C = -1;
        }
    }
    int state = func_003FFBC0(Port, Slot);
    if (state == 0 || state == 7) {
        Unknown50 = 0;
        Unknown48 = 1;
    }
    switch (Unknown48) {
    case 1:
        if (state == 6 || state == 2) {
            Unknown54 = 0;
            Unknown58 = 0;
            Unknown5C = 0;
            int id = func_003FFFA0(Port, Slot, 1, 0);
            if (id != 0) {
                switch (func_003FFFA0(Port, Slot, 2, 0)) {
                case 0:
                    if (id == 4) {
                        Unknown48 = 10;
                    }
                    break;
                case 4:
                    Unknown48 = 2;
                    break;
                case 7:
                    Unknown58 = 1;
                    Unknown48 = 2;
                    break;
                }
            }
        }
        break;
    case 2:
        if (!Unknown58 || !Unknown50) {
            int result = func_004000D8(Port, Slot, 1, 3);
            if (result == 1) {
                Unknown50 = result;
                Unknown48 = 3;
            }
        } else {
            Unknown48 = 4;
        }
        break;
    case 3:
        if (func_003FFBC0(Port, Slot) != 5) {
            Unknown48 = 1;
        }
        break;
    case 4:
        if (func_00400490(Port, Slot) == 1) {
            Unknown48 = 5;
        } else {
            Unknown48 = 7;
        }
        break;
    case 5:
        if (func_004004F0(Port, Slot) == 1) {
            Unknown4C = 0;
            Unknown48 = 6;
        }
        break;
    case 6: {
        int result = func_003FFCD8(Port, Slot);
        if (result == 1) {
            Unknown48 = 1;
            Unknown50 = 0;
        } else if (result == 0) {
            if (++Unknown4C >= 5) {
                Unknown54 = 1;
                Unknown48 = 7;
            }
        } else {
            Unknown4C = 0;
        }
        break;
    }
    case 7:
        if (func_003FFD60(Port, Slot, -1, 0) != 0) {
            Unknown48 = 8;
        } else {
            Unknown48 = 10;
        }
        break;
    case 8:
        if (func_00400250(Port, Slot, actAlign) == 1) {
            Unknown4C = 0;
            Unknown48 = 9;
        }
        break;
    case 9: {
        int result = func_003FFCD8(Port, Slot);
        if (result == 1) {
            Unknown48 = 1;
            Unknown50 = 0;
        } else if (result == 0) {
            if (++Unknown4C >= 5) {
                Unknown5C = 1;
                Unknown48 = 10;
            }
        } else {
            Unknown4C = 0;
        }
        break;
    }
    case 10:
        if (func_003FFA58(Port, Slot, data) == 0 || data[0] != 0) {
            Unknown50 = 0;
            Unknown48 = 1;
        } else {
            read = 1;
        }
        break;
    }
    count = 0;
    if (read) {
        count = 24;
        // The buttons are active low.
        buttons[0] = !(data[2] & 0x01) ? 1.0f : 0.0f; // select
        buttons[1] = !(data[2] & 0x08) ? 1.0f : 0.0f;    // start
        buttons[2] = !(data[2] & 0x02) ? 1.0f : 0.0f;    // L3
        buttons[3] = !(data[2] & 0x04) ? 1.0f : 0.0f;    // R3
        if (Unknown54) {
            buttons[4] = data[8] * (1.0f / 255.0f);
            buttons[5] = data[9] * (1.0f / 255.0f);
            buttons[6] = data[10] * (1.0f / 255.0f);
            buttons[7] = data[11] * (1.0f / 255.0f);
            buttons[8] = data[12] * (1.0f / 255.0f);
            buttons[9] = data[13] * (1.0f / 255.0f);
            buttons[10] = data[14] * (1.0f / 255.0f);
            buttons[11] = data[15] * (1.0f / 255.0f);
            buttons[12] = data[16] * (1.0f / 255.0f);
            buttons[13] = data[17] * (1.0f / 255.0f);
            buttons[14] = data[18] * (1.0f / 255.0f);
            buttons[15] = data[19] * (1.0f / 255.0f);
        } else {
            buttons[4] = !(data[2] & 0x20) ? 1.0f : 0.0f;
            buttons[5] = !(data[2] & 0x80) ? 1.0f : 0.0f;
            buttons[6] = !(data[2] & 0x10) ? 1.0f : 0.0f;
            buttons[7] = !(data[2] & 0x40) ? 1.0f : 0.0f;
            buttons[8] = !(data[3] & 0x10) ? 1.0f : 0.0f;
            buttons[9] = !(data[3] & 0x20) ? 1.0f : 0.0f;
            buttons[10] = !(data[3] & 0x40) ? 1.0f : 0.0f;
            buttons[11] = !(data[3] & 0x80) ? 1.0f : 0.0f;
            buttons[12] = !(data[3] & 0x04) ? 1.0f : 0.0f;
            buttons[13] = !(data[3] & 0x08) ? 1.0f : 0.0f;
            buttons[14] = !(data[3] & 0x01) ? 1.0f : 0.0f;
            buttons[15] = !(data[3] & 0x02) ? 1.0f : 0.0f;
        }
        if (Unknown58) {
            // Each stick axis as two halves past a dead zone: 0-0x4F one way, 0xB0-0xFF the other.
            {
                int low = (0x4F - data[4]) * 255 / 0x4F;
                if (low < 0) {
                    low = 0;
                }
                buttons[16] = low * (1.0f / 255.0f);
                int high = (data[4] - 0xB0) * 255 / 0x4F;
                if (high < 0) {
                    high = 0;
                }
                buttons[17] = high * (1.0f / 255.0f);
            }
            {
                int low = (0x4F - data[5]) * 255 / 0x4F;
                if (low < 0) {
                    low = 0;
                }
                buttons[18] = low * (1.0f / 255.0f);
                int high = (data[5] - 0xB0) * 255 / 0x4F;
                if (high < 0) {
                    high = 0;
                }
                buttons[19] = high * (1.0f / 255.0f);
            }
            {
                int low = (0x4F - data[6]) * 255 / 0x4F;
                if (low < 0) {
                    low = 0;
                }
                buttons[20] = low * (1.0f / 255.0f);
                int high = (data[6] - 0xB0) * 255 / 0x4F;
                if (high < 0) {
                    high = 0;
                }
                buttons[21] = high * (1.0f / 255.0f);
            }
            {
                int low = (0x4F - data[7]) * 255 / 0x4F;
                if (low < 0) {
                    low = 0;
                }
                buttons[22] = low * (1.0f / 255.0f);
                int high = (data[7] - 0xB0) * 255 / 0x4F;
                if (high < 0) {
                    high = 0;
                }
                buttons[23] = high * (1.0f / 255.0f);
            }
        } else {
            buttons[16] = 0.0f;
            buttons[17] = 0.0f;
            buttons[18] = 0.0f;
            buttons[19] = 0.0f;
            buttons[20] = 0.0f;
            buttons[21] = 0.0f;
            buttons[22] = 0.0f;
            buttons[23] = 0.0f;
        }
    }
    if (Unknown48 == 10 && (SmallMotor != Unknown34 || LargeMotor != Unknown3C)) {
        Unknown40[0] = SmallMotor;
        Unknown40[1] = LargeMotor;
        Unknown34 = SmallMotor;
        Unknown3C = LargeMotor;
        func_00400190(Port, Slot, Unknown40);
    }
    return count;
}
#endif

INCLUDE_ASM("input/ps2pad", numActuators__13cPS2PadDevice);
#ifdef SKIP_ASM
int cPS2PadDevice::numActuators()
{
    return 2;
}
#endif

INCLUDE_ASM("input/ps2pad", setActuator__13cPS2PadDeviceif);
#ifdef SKIP_ASM
// Clamps x to [lo, hi].
inline int bracketSpeed(int lo, int x, int hi)
{
    return x < lo ? lo : x <? hi;
}

// Actuator 1 is the small motor (on or off); the other is the large motor (off, or a speed from 50 to 255).
void cPS2PadDevice::setActuator(int actuator, float strength)
{
    if (actuator == 1) {
        SmallMotor = strength != 0.0f ? 1 : 0;
    } else {
        LargeMotor = strength != 0.0f ? bracketSpeed(50, static_cast<int>(strength * 205.0f + 50.0f), 255) : 0;
    }
}
#endif

INCLUDE_ASM("input/ps2pad", _$_10cPadDevice);
#ifdef SKIP_ASM
// cPadDevice::~cPadDevice(), emitted here by the pragma from its inline in paddevice.h.
#endif

INCLUDE_RODATA("input/ps2pad", _vt$13cPS2PadDevice);

INCLUDE_RODATA("input/ps2pad", _vt$10cPadDevice);

