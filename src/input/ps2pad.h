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
    virtual int sampleButtons(float* buttons, int maxbuttons);
    virtual int numActuators();
    virtual void setActuator(int actuator, float strength);

    /* 0x04 */ int Port;
    /* 0x08 */ int Slot;
    /* 0x0C */ char Unknown0C[0x24];
    // The two motors' strengths: the small one is on or off, the large one 0 or 50 to 255.
    /* 0x30 */ int SmallMotor;
    /* 0x34 */ int LastSmallMotor; // descriptive name: the values last sent to the pad (-1 after opening)
    /* 0x38 */ int LargeMotor;
    /* 0x3C */ int LastLargeMotor; // descriptive name
    /* 0x40 */ unsigned char ActDirect[8]; // descriptive name (after libpad's scePadSetActDirect): the motor bytes sent to the pad
    // sampleButtons' setup state machine: 0 port closed, 1 find the pad's mode, 2 set analog mode, 3 wait for it,
    // 4-6 enter pressure mode, 7-9 set up the motors, 10 ready.
    /* 0x48 */ int SetupState; // descriptive name
    /* 0x4C */ int WaitFrames; // descriptive name: frames the last request has been done for
    /* 0x50 */ int AnalogMode; // descriptive name: analog mode set
    /* 0x54 */ int PressureMode; // descriptive name: pressure-sensitive buttons on
    /* 0x58 */ int DualShock2; // descriptive name: a DualShock 2 (analog sticks)
    /* 0x5C */ int MotorsReady; // descriptive name: motors set up
    /* 0x60 */ char Unknown60[0x20];
    /* 0x80 */ char PadDMABuf[0x100]; // July 17 assert "int(PadDMABuf) % 64 == 0": libpad's buffer for the port
};

#endif /* INPUT_PS2PAD_H */
