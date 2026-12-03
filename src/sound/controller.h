#ifndef SOUND_CONTROLLER_H
#define SOUND_CONTROLLER_H

#include "common.h"
#include "sound/banksys.h"

// Starts and tracks sounds. PSP name and layout: cBankSys at 0x0 (and with it the pointer to the virtual
// cBankManager), the vtable pointer at 0xC, execFlag at 0x10. Only the members used by decompiled code are declared.
class cController : public cBankSys {
public:
    cController(int maxBanks, eSOUNDDEF_MODE mode);

    /* 0x10 */ int execFlag; // PSP name
};

#endif /* SOUND_CONTROLLER_H */
