#ifndef SOUND_MIDISYS_H
#define SOUND_MIDISYS_H

#include "common.h"
#include "sound/banksys.h"

// The MIDI bank system (July 17 name and file, sound/midisys.cpp; its vtables _vt$8cMidiSys$9cSoundSys at 0x4839F0
// and _vt$8cMidiSys$12cBankManager at 0x483A10). cBankSys at 0x0 (and with it the pointer to the virtual
// cBankManager), the vtable pointer at 0xC. The PSP build has no cMidiSys. Only the members used by decompiled code
// are declared.
struct tEchoMonitor;

class cMidiSys : public cBankSys {
public:
    cMidiSys(int maxBanks, eSOUNDDEF_MODE mode);
    ~cMidiSys();
    // Opens a level of play options for a MIDI sequence (descriptive name).
    void MIDI_Open(int bank, char* data);
    int MIDI_Play(); // plays it with the current options (descriptive name)
    // The MIDI echo monitor callback: plays the monitor sequence again at its volume (descriptive name).
    int EchoCallback(tEchoMonitor* monitor);

    // A 0x20-byte new[] buffer ("MIDIBANKS").
    /* 0x10 */ char* Unknown10;
};

// The MIDI system, set by its constructor and cleared by its destructor (gp-relative; see docs/unnamed_symbols.md).
extern cMidiSys* gpMidiSys;

#endif /* SOUND_MIDISYS_H */
