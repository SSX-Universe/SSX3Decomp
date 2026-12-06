#ifndef FE_FESOUND_H
#define FE_FESOUND_H

#include "common.h"
#include "ui/uisound.h"

// The overlay UI sounds. Retail vtable D_00469318.
class cOVSound : public cUISoundInterface {
public:
    cOVSound();
    virtual ~cOVSound();
    virtual void playSound(int sound);
    virtual void soundInitialize(); // PSP names (empty on the PS2)
    virtual void soundShutdown();

    // vtable pointer at 0x0
    /* 0x4 */ int mDummyVar;
};

#endif /* FE_FESOUND_H */
