#ifndef UTIL_BXPS2MEMCARD_H
#define UTIL_BXPS2MEMCARD_H

#include "main/memcard.h"

// The PS2 memory card device. Only the members used by decompiled code are declared.
class cPS2MemCard : public cMemCard {
public:
    virtual ~cPS2MemCard();
    virtual void GetStatus(unsigned short* text);
    virtual bool IsInvalid(int device);
    virtual bool IsInvalid();
    void func_002C53E0(int device, unsigned short* text); // the status line for a device

    /* 0x04 */ char Unknown04[0x8];
    /* 0x0C */ int Device; // the current device
};

#endif /* UTIL_BXPS2MEMCARD_H */
