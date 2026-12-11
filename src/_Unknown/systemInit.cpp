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
void discTraySyncTask();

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

    gpIopLoader->init();
    gpIopLoader->loadModule("SIO2MAN.IRX", 1, 0, 0);
    gpIopLoader->loadModule("PADMAN.IRX", 1, 0, 0);
    gpIopLoader->loadModule("LIBSD.IRX", 1, 0, 0);
    gpIopLoader->loadModule("SNDDRV.IRX", 1, 0, 0);
    gpIopLoader->loadModule("MCMAN.IRX", 1, 0, 0);
    gpIopLoader->loadModule("MCSERV.IRX", 1, 0, 0);
    func_00409940();
    func_003FF4A8(0);
    sceCdReadClock(&clock);
    BXsrand(((unsigned int*)&clock)[0] ^ (((unsigned int*)&clock)[1] << 3));
    THREAD_init();
    heap = (char*)func_004188C0(0x400);
    func_00418910(heap);
    heapStart = (((int)heap + 0x3F) & -0x40) + 0x800;
    cMemMan::initialize((void*)heapStart, (int)EndOfHeap() - heapStart);
    TIMER_setvideomode(1);
    TIMER_init(0x3C);
    opts.size = 0x24;
    FILESYS_getopts(&opts);
    opts.free = MEM_free;
    opts.free = MEM_free;
    opts.Unknown0C = 2;
    opts.free = MEM_free;
    opts.malloc = (char* (*)(const char*, int, int))MEM_alloc;
    opts.free = MEM_free;
    opts.Unknown0C = 2;
    FILESYS_setopts(&opts);
    FILESYS_init(0x30, 0x1F4, 0x20);
    ASYNCFILE_init(0x10, 0);
    SYNCTASK_del((void*)CDVD_checkread);
    SYNCTASK_add((void*)discTraySyncTask, 0, 0);
    FILESYS_setcurrentpath("cd:");
}
#endif
