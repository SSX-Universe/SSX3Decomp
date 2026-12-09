#include "common.h"
#include "online/dnasman.h"
#include "bx/memman.h"
#include "synctask.h"
#include "thread.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2EC8[] = "DNASMAN";
#endif

INCLUDE_ASM("_Unknown/func_002560B0", func_002560B0__Fv);
#ifdef SKIP_ASM
// Runs the DNAS authentication to the end, stepping it once a tick (the debug menu's network mode 4; unnamed).
void func_002560B0()
{
    tUnknownDNASAuth* auth = new ("DNASMAN", 0x20000000, 0) tUnknownDNASAuth;
    auth->func_00256258(0);
    while (!auth->isLoaded()) {
        auth->func_002563F8();
        SYNCTASK_run(0);
        THREAD_yieldticks(1);
    }
    auth->func_002562D0();
    while (!auth->isFinished()) {
        auth->func_002563F8();
        SYNCTASK_run(0);
        THREAD_yieldticks(1);
    }
    auth->func_002563A8();
    delete auth;
}
#endif
