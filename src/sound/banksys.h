#ifndef SOUND_BANKSYS_H
#define SOUND_BANKSYS_H

#include "common.h"
#include "sound/bankmanager.h"

// Picks the sound bank and patch per play-options level (cSndPlayOpts::mInst). Only the members used by
// decompiled code are declared.
class cBankSys : virtual public cBankManager {
public:
    cBankSys(int maxBanks, eSOUNDDEF_MODE mode);
    ~cBankSys();
    // Returns the handle of the sound it starts (func_002906B8). See docs/unnamed_symbols.md.
    virtual int func_002BA6B0(int unknown1, int unknown2);
    void SFX_Bank(int bank);
    void SFX_Patch(int patch);
    int Play2DCallback(class cMonitorInstance* instance); // PSP name: plays a delayed 2D sound

    // virtual base pointer (cBankManager) at 0x0
    /* 0x4 */ int* mBank;
    /* 0x8 */ int* mPatch;
    // vtable pointer at 0xC
};

#endif /* SOUND_BANKSYS_H */
