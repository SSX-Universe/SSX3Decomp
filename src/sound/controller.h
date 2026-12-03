#ifndef SOUND_CONTROLLER_H
#define SOUND_CONTROLLER_H

#include "common.h"
#include "sound/banksys.h"

// Starts and tracks sounds. PSP name and layout: cBankSys at 0x0 (and with it the pointer to the virtual
// cBankManager), the vtable pointer at 0xC, execFlag at 0x10. Only the members used by decompiled code are declared.
class cController : public cBankSys {
public:
    cController(int maxBanks, eSOUNDDEF_MODE mode);
    ~cController();

    // The PSP build has execFlag here; the PS2 constructor puts a 0x20-byte new[] buffer here instead.
    /* 0x10 */ char* Unknown10;
};

// The controller, set by its constructor and cleared by its destructor (gp-relative; see docs/unnamed_symbols.md).
extern cController* D_004A3744;

#endif /* SOUND_CONTROLLER_H */
