#include "common.h"
#include "sound/crowdsys.h"

INCLUDE_ASM("_Unknown/func_002A8450", func_002A8450__9cCrowdSysiPc);
#ifdef SKIP_ASM
// Opens a level of play options for a MIDI sound and records its bank and data in that level's 8-byte MIDIBANKS
// entry (cMidiSys::Unknown10: the bank, then the data).
void cCrowdSys::func_002A8450(int bank, char* data)
{
    OPTS_Open();
    *reinterpret_cast<int*>(Unknown10 + mInst * 8) = bank;
    *reinterpret_cast<char**>(Unknown10 + mInst * 8 + 4) = data;
}
#endif
