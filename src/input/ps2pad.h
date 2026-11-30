#ifndef INPUT_PS2PAD_H
#define INPUT_PS2PAD_H

#include "common.h"
#include "input/padcache.h"

// A PS2 pad (name and vtable order from the July 17 prototype's _vt$13cPS2PadDevice). Allocated with tag "PS2Pad",
// 0x180 bytes. Only what decompiled code uses is declared.
class cPS2PadDevice : public cPadDevice {
public:
    cPS2PadDevice(int port, int slot);
    virtual ~cPS2PadDevice();
    virtual int sampleButtons(float* buttons, int maxButtons);
    virtual int numActuators();
    virtual void setActuator(int actuator, float strength);

    /* 0x04 */ int Port;
    /* 0x08 */ int Slot;
    /* 0x0C */ char Unknown0C[0x24];
    // The two motors' strengths: the small one is on or off, the large one 0 or 50 to 255.
    /* 0x30 */ int SmallMotor;
    /* 0x34 */ char Unknown34[0x4];
    /* 0x38 */ int LargeMotor;
    /* 0x3C */ char Unknown3C[0xC];
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ int Unknown50;
    /* 0x54 */ int Unknown54;
    /* 0x58 */ int Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ char Unknown60[0x120];
};

#endif /* INPUT_PS2PAD_H */
