#include "common.h"
#include "realmem.h"
#include "synctask.h"
#include "realtimer.h"

// One synchronous task slot. Only the function is known (SYNCTASK_add stores it first; the PSP type of the
// function is SYNCTASKFUNC). No PSP struct for the slot; July 17 checked, no name.
struct SYNCTASK {
    /* 0x0 */ void* func;
    /* 0x4 */ int Unknown4;
    /* 0x8 */ int Unknown8;
    /* 0xC */ int UnknownC;
};

// The synchronous task table, 16 slots (0x100 bytes).
extern SYNCTASK systemtasksubs[];
// How many SYNCTASK_add calls are in progress (raised and lowered around the table search). Name and the next one's
// from the MOH and GoldenEye (GC) symbol tables: systask.cpp's function statics reentry and lastsystemtask.
int reentry = 0;
// The current task tick (name unknown). Volatile: SYNCTASK_run rereads it around each call, as the timer moves it on.
extern volatile int libticks;
// The tick of the last SYNCTASK_run.
int lastsystemtask = 0;

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_init);
#ifdef SKIP_ASM
void SYNCTASK_init(void)
{
    MEM_fill(systemtasksubs, 0, 0x100);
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
    skip = reentry++;
    for (i = 0; i < 16; i++) {
        if (systemtasksubs[i].func == func) {
            slot = i;
        } else if (systemtasksubs[i].func == 0 && slot == -1) {
            if (skip != 0) {
                skip--;
            } else {
                slot = i;
            }
        }
    }
    if (slot != -1) {
        systemtasksubs[slot].func = func;
        systemtasksubs[slot].Unknown4 = interval;
        systemtasksubs[slot].Unknown8 = libticks + delay;
        systemtasksubs[slot].UnknownC = 0;
    }
    reentry--;
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_del);
#ifdef SKIP_ASM
void SYNCTASK_del(void* func)
{
    int i;

    for (i = 0; i < 16 && systemtasksubs[i].func != func; i++) {
    }
    if (i < 16 && systemtasksubs[i].func == func) {
        systemtasksubs[i].func = 0;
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
    lastsystemtask = libticks;
    for (i = 0; i < 16; i++) {
        func = systemtasksubs[i].func;
        // A task is skipped while it is already running (UnknownC), so a task can call SYNCTASK_run.
        if (func != 0 && libticks >= systemtasksubs[i].Unknown8 && systemtasksubs[i].UnknownC == 0) {
            systemtasksubs[i].UnknownC = 1;
            result |= ((int (*)(int, int))func)(arg, libticks - systemtasksubs[i].Unknown8);
            systemtasksubs[i].UnknownC = 0;
            systemtasksubs[i].Unknown8 = libticks + systemtasksubs[i].Unknown4;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/system/cmn/systask", SYNCTASK_runticks);
#ifdef SKIP_ASM
// Runs the sync tasks for up to ticks ticks, stopping early when one returns nonzero.
int SYNCTASK_runticks(int ticks)
{
    int result = 0;
    int end = TIMER_gettick() + ticks;
    while (TIMER_gettick() < end && !result) {
        result = SYNCTASK_run(0);
    }
    return result;
}
#endif
