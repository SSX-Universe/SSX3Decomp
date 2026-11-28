#ifndef SOUND_BANKSYS_H
#define SOUND_BANKSYS_H

#include "common.h"
#include "sound/bankmanager.h"

// Picks the sound bank and patch per play-options level (cSndPlayOpts::mInst). Only the members used by
// decompiled code are declared.
class cBankSys : virtual public cBankManager {
public:
    cBankSys(int maxBanks, eSOUNDDEF_MODE mode);
    void SFX_Bank(int bank);
    void SFX_Patch(int patch);

    // virtual base pointer (cBankManager) at 0x0
    /* 0x4 */ int* mBank;
    /* 0x8 */ int* mPatch;
};

#endif /* SOUND_BANKSYS_H */
