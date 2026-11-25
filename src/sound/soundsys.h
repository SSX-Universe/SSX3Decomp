#ifndef SOUND_SOUNDSYS_H
#define SOUND_SOUNDSYS_H

#include "common.h"

class cSoundManager;

// The base of every sound system class, always inherited virtually (cSndPlayOpts, cBankManager...).
// Size 0x8 in the PSP build, with its vtable pointer at 0x4; its virtual functions aren't declared yet.
class cSoundSys {
public:
    /* 0x0 */ cSoundManager* pManager;
};

#endif /* SOUND_SOUNDSYS_H */
