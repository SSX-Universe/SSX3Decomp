#ifndef INPUT_PADDEVICE_H
#define INPUT_PADDEVICE_H

#pragma interface

#include "common.h"

// One game pad. input/ps2pad holds the out-of-line copy of the destructor. Only what decompiled code uses is
// declared.
class cPadDevice {
public:
    virtual ~cPadDevice() {}
    // Fills buttons with up to maxButtons values and returns how many.
    virtual int sampleButtons(float* buttons, int maxButtons) = 0;
    virtual int numActuators();
    virtual void setActuator(int actuator, float strength);
    void clearAllVibrations();
    // Creates up to maxDevices platform pad devices in devices and returns how many (PSP name; defined in padcache).
    static int construct(cPadDevice** devices, int maxDevices);
};

#endif /* INPUT_PADDEVICE_H */
