#ifndef FE_FESOUND_H
#define FE_FESOUND_H

#pragma interface

#include "common.h"
#include "ui/uisound.h"

// The overlay UI sounds. Retail vtable _vt$8cOVSound.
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


// Out-of-line copies in inline/fesound_1E0780 (#pragma implementation).

inline cOVSound::~cOVSound() {}

inline void cOVSound::soundInitialize() {}

inline void cOVSound::soundShutdown() {}

#endif /* FE_FESOUND_H */
