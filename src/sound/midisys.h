#ifndef SOUND_MIDISYS_H
#define SOUND_MIDISYS_H

#include "common.h"
#include "sound/banksys.h"

// The MIDI bank system (July 17 name and file, sound/midisys.cpp; its vtables _vt$8cMidiSys$9cSoundSys at 0x4839F0
// and _vt$8cMidiSys$12cBankManager at 0x483A10). cBankSys at 0x0 (and with it the pointer to the virtual
// cBankManager), the vtable pointer at 0xC. The PSP build has no cMidiSys. Only the members used by decompiled code
// are declared.
class cMidiSys : public cBankSys {
public:
    cMidiSys(int maxBanks, eSOUNDDEF_MODE mode);
    ~cMidiSys();

    // A 0x20-byte new[] buffer ("MIDIBANKS").
    /* 0x10 */ char* Unknown10;
};

// The MIDI system, set by its constructor and cleared by its destructor (gp-relative; see docs/unnamed_symbols.md).
extern cMidiSys* D_004A3744;

#endif /* SOUND_MIDISYS_H */
