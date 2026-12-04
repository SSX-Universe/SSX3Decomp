#include "common.h"
#include "sound/controller.h"

INCLUDE_ASM("sound/controller", __11cControllerii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cController::cController(int maxBanks, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode), cBankSys(maxBanks, mode)
{
    func_003B97D8();
    Unknown10 = new ("MIDIBANKS", 0, 0) char[0x20];
    D_004A3744 = this;
}
#endif

INCLUDE_ASM("sound/controller", _$_11cController);
#ifdef SKIP_ASM
cController::~cController()
{
    delete[] Unknown10;
    D_004A3744 = 0;
    func_003B9880();
}
#endif

INCLUDE_RODATA("sound/controller", D_00483148);

