#ifndef SOUND_BANKSYS_H
#define SOUND_BANKSYS_H

#pragma interface

#include "common.h"
#include "sound/bankmanager.h"

// Picks the sound bank and patch per play-options level (cSndPlayOpts::mInst). Only the members used by
// decompiled code are declared.
class cBankSys : virtual public cBankManager {
public:
    cBankSys(int maxBanks, eSOUNDDEF_MODE mode);
    ~cBankSys();
    // PSP name (the PSP body is SFX_Begin then SFX_End, and PlayPauseSound calls it virtually): plays the bank's
    // patch, returning the handle of the sound it starts (SFX_End).
    virtual int SFX_Play2D(int bank, int patch);
    // PSP name (DWARF method list only: it follows SFX_Play2D, as 0x2BA920 follows 0x2BA6B0): SFX_Play2D at volume.
    // No callers.
    int SFX_Play2DVol(int bank, int patch, int volume);
    // PSP name (the same calls in the same order): plays the current play-options level's patch and closes the
    // level; returns the sound handle, or -1.
    int SFX_End();
    void SFX_Bank(int bank);
    void SFX_Patch(int patch);
    int Play2DCallback(class cMonitorInstance* instance); // PSP name: plays a delayed 2D sound
    // Unnamed (devvy: SFX_Begin): opens a level of play options for a sound (no bank or patch yet).
    void SFX_Begin();
    // Unnamed (devvy: SFX_Begin1): OPTS_Open, then the bank for the new level.
    void SFX_Begin(int bank);
    // Opens a level of play options for a sound of the bank (PSP name; out of line there).
    void SFX_Begin(int bank, int patch)
    {
        OPTS_Open();
        mBank[mInst] = bank;
        mPatch[mInst] = patch;
    }
    // PSP name (same calls in the same order): Play2DCallback that also sets the pitch multiplier.
    int Play2DCallbackWithPitchMult(class cMonitorInstance* instance);

    // virtual base pointer (cBankManager) at 0x0
    /* 0x4 */ int* mBank;
    /* 0x8 */ int* mPatch;
    // vtable pointer at 0xC
};

// The one cBankSys, set by its constructor (see docs/unnamed_symbols.md).
extern cBankSys* gBankSys;

// Inline bodies (their out-of-line copies are in inline/banksys_2B9FB8).
// Sets the bank for the current play-options level.
inline void cBankSys::SFX_Bank(int bank)
{
    mBank[mInst] = bank;
}

// Sets the patch for the current play-options level.
inline void cBankSys::SFX_Patch(int patch)
{
    mPatch[mInst] = patch;
}

// Inline bodies; their out-of-line copies are in inline/banksys_2B9FB8.cpp.

// Opens a level of play options for a sound (devvy: cBankSys::SFX_Begin; no source name for the overload).
inline void cBankSys::SFX_Begin()
{
    OPTS_Open();
}

// Opens a level of play options and sets its bank (devvy: cBankSys::SFX_Begin1).
inline void cBankSys::SFX_Begin(int bank)
{
    OPTS_Open();
    mBank[mInst] = bank;
}

// Opens a level of play options for the bank and patch and starts the sound, returning its handle (PSP name).
inline int cBankSys::SFX_Play2D(int bank, int patch)
{
    SFX_Begin(bank, patch);
    return SFX_End();
}

// SFX_Play2D with the volume of the new play-options level set before the sound starts (PSP name).
inline int cBankSys::SFX_Play2DVol(int bank, int patch, int volume)
{
    SFX_Begin(bank, patch);
    OPTS_Vol(volume);
    return SFX_End();
}

#endif /* SOUND_BANKSYS_H */
