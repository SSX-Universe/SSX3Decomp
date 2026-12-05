#include "common.h"
#include "realmem.h"
#include "synctask.h"

// One synchronous task slot. Only the function is known (SYNCTASK_add stores it first; the PSP type of the
// function is SYNCTASKFUNC). No PSP struct for the slot; July 17 checked, no name.
struct tUnknownSyncTask {
    /* 0x0 */ void* func;
    /* 0x4 */ int Unknown4;
    /* 0x8 */ int Unknown8;
    /* 0xC */ int UnknownC;
};

// The synchronous task table, 16 slots (0x100 bytes).
extern tUnknownSyncTask D_0051ED98[];
// How many SYNCTASK_add calls are in progress (raised and lowered around the table search; name unknown).
extern int D_00450E00;
// The current task tick (name unknown). Volatile: SYNCTASK_run rereads it around each call, as the timer moves it on.
extern volatile int D_00450DD0;
// The tick of the last SYNCTASK_run (name unknown).
extern int D_00450E04;

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_init);
#ifdef SKIP_ASM
void SYNCTASK_init(void)
{
    MEM_fill(D_0051ED98, 0, 0x100);
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_add);
#ifdef SKIP_ASM
void SYNCTASK_add(void* func, int interval, int delay)
{
    int skip;
    int slot;
    int i;

    slot = -1;
    if (interval == -1) {
        interval = 0;
    } else if (interval == 0) {
        interval = 1;
    }
    // A nested call skips one free slot per level, so it doesn't take the slot the outer call is filling.
    skip = D_00450E00++;
    for (i = 0; i < 16; i++) {
        if (D_0051ED98[i].func == func) {
            slot = i;
        } else if (D_0051ED98[i].func == 0 && slot == -1) {
            if (skip != 0) {
                skip--;
            } else {
                slot = i;
            }
        }
    }
    if (slot != -1) {
        D_0051ED98[slot].func = func;
        D_0051ED98[slot].Unknown4 = interval;
        D_0051ED98[slot].Unknown8 = D_00450DD0 + delay;
        D_0051ED98[slot].UnknownC = 0;
    }
    D_00450E00--;
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_del);
#ifdef SKIP_ASM
void SYNCTASK_del(void* func)
{
    int i;

    for (i = 0; i < 16 && D_0051ED98[i].func != func; i++) {
    }
    if (i < 16 && D_0051ED98[i].func == func) {
        D_0051ED98[i].func = 0;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_run);
#ifdef SKIP_ASM
int SYNCTASK_run(int arg)
{
    int result;
    int i;
    void* func;

    result = 0;
    D_00450E04 = D_00450DD0;
    for (i = 0; i < 16; i++) {
        func = D_0051ED98[i].func;
        // A task is skipped while it is already running (UnknownC), so a task can call SYNCTASK_run.
        if (func != 0 && D_00450DD0 >= D_0051ED98[i].Unknown8 && D_0051ED98[i].UnknownC == 0) {
            D_0051ED98[i].UnknownC = 1;
            result |= ((int (*)(int, int))func)(arg, D_00450DD0 - D_0051ED98[i].Unknown8);
            D_0051ED98[i].UnknownC = 0;
            D_0051ED98[i].Unknown8 = D_00450DD0 + D_0051ED98[i].Unknown4;
        }
    }
    return result;
}
#endif
