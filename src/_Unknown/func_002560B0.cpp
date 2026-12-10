#include "common.h"
#include "online/dnasman.h"
#include "bx/memman.h"
#include "synctask.h"
#include "thread.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2EC8[] = "DNASMAN";
#endif

INCLUDE_ASM("_Unknown/func_002560B0", runDnasAuth__Fv);
#ifdef SKIP_ASM
// Runs the DNAS authentication to the end, stepping it once a tick (the debug menu's network mode 4; unnamed).
void runDnasAuth()
{
    tUnknownDNASAuth* auth = new ("DNASMAN", 0x20000000, 0) tUnknownDNASAuth;
    auth->loadOverlay(0);
    while (!auth->isLoaded()) {
        auth->update();
        SYNCTASK_run(0);
        THREAD_yieldticks(1);
    }
    auth->start();
    while (!auth->isFinished()) {
        auth->update();
        SYNCTASK_run(0);
        THREAD_yieldticks(1);
    }
    auth->purge();
    delete auth;
}
#endif
