#include "common.h"
#include "sound/midisys.h"

INCLUDE_ASM("sound/midisys", __8cMidiSysii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cMidiSys::cMidiSys(int maxBanks, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode), cBankSys(maxBanks, mode)
{
    func_003B97D8();
    Unknown10 = new ("MIDIBANKS", 0, 0) char[0x20];
    D_004A3744 = this;
}
#endif

INCLUDE_ASM("sound/midisys", _$_8cMidiSys);
#ifdef SKIP_ASM
cMidiSys::~cMidiSys()
{
    delete[] Unknown10;
    D_004A3744 = 0;
    func_003B9880();
}
#endif

INCLUDE_RODATA("sound/midisys", D_00483148);

