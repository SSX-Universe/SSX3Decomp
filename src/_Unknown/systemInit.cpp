#include "common.h"
#include "bx/ps2main.h"
#include "bx/bxutil.h"
#include "bx/memman.h"
#include "asyncfile.h"
#include "eekernel.h"
#include "filesys.h"
#include "libscf.h"
#include "ps2libc.h"
#include "realmem.h"
#include "realtimer.h"
#include "synctask.h"
#include "thread.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3ED8[] = "cd:";
#endif

// The synchronous task that watches the disc tray (asm only, unnamed).
void func_0031AD20();

INCLUDE_ASM("_Unknown/systemInit", systemInit__Fv);
#ifdef SKIP_ASM
// Boot-time setup: the IOP modules, the clock-seeded random numbers, the heap, timer, file system and the disc
// device (the PSP build creates its own heap and loads PRX modules instead).
void systemInit()
{
    sceCdCLOCK clock;
    FILESYSOPTS opts;
    char* heap;
    int heapStart;

    D_004A3E94->func_00319610();
    D_004A3E94->func_00319718("SIO2MAN.IRX", 1, 0, 0);
    D_004A3E94->func_00319718("PADMAN.IRX", 1, 0, 0);
    D_004A3E94->func_00319718("LIBSD.IRX", 1, 0, 0);
    D_004A3E94->func_00319718("SNDDRV.IRX", 1, 0, 0);
    D_004A3E94->func_00319718("MCMAN.IRX", 1, 0, 0);
    D_004A3E94->func_00319718("MCSERV.IRX", 1, 0, 0);
    func_00409940();
    func_003FF4A8(0);
    sceCdReadClock(&clock);
    BXsrand(((unsigned int*)&clock)[0] ^ (((unsigned int*)&clock)[1] << 3));
    THREAD_init();
    heap = (char*)func_004188C0(0x400);
    func_00418910(heap);
    heapStart = (((int)heap + 0x3F) & -0x40) + 0x800;
    cMemMan::initialize((void*)heapStart, (int)EndOfHeap() - heapStart);
    func_003E6690(1);
    TIMER_init(0x3C);
    opts.size = 0x24;
    func_003DE928(&opts);
    opts.free = MEM_free;
    opts.free = MEM_free;
    opts.Unknown0C = 2;
    opts.free = MEM_free;
    opts.malloc = (char* (*)(const char*, int, int))MEM_alloc;
    opts.free = MEM_free;
    opts.Unknown0C = 2;
    func_003DE9B8(&opts);
    FILESYS_init(0x30, 0x1F4, 0x20);
    ASYNCFILE_init(0x10, 0);
    SYNCTASK_del((void*)func_003E4000);
    SYNCTASK_add((void*)func_0031AD20, 0, 0);
    func_003DDE78("cd:");
}
#endif
