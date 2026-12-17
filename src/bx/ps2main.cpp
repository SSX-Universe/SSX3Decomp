#include "common.h"
#include "main/ssxapp.h"
#include <string.h>
#include "eekernel.h"
#include "bx/appmodule.h"
#include "bx/ps2main.h"
#include "network/gamecomm.h"
#include "bx/bxutil.h"
#include "bx/memman.h"
#include "asyncfile.h"
#include "filesys.h"
#include "libscf.h"
#include "ps2libc.h"
#include "realmem.h"
#include "realtimer.h"
#include "synctask.h"
#include "thread.h"
#include "bx/appman.h"
#include "libcdvd.h"
#include "sifcmd.h"

#ifdef SKIP_ASM
// .sdata just before this file's piece in retail: it stays in the asm piece (the piece has to start 8-aligned for
// the "cd:" literal).
int gMainThreadId = -1;
int gDiscTrayOpened = 0;
int gDiscTrayClearRequest = 1;
#endif
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3ED8[] = "cd:";
#endif

#ifdef VERSION_US // not in PAL v1.00
INCLUDE_ASM("bx/ps2main", callWithFpuSaved__FiPvT1);
#ifdef SKIP_ASM

// Eight FPU registers ($f<r0> to $f<r0 + 7>) to or from save[i] to save[i + 7], through $2.
#define FPR_SAVE8(i, r0, r1, r2, r3, r4, r5, r6, r7)                                                                \
    __asm__ __volatile__("mfc1 $2, $f" #r0 "\n\tsw $2, %0\n\tmfc1 $2, $f" #r1 "\n\tsw $2, %1\n\t"                   \
                         "mfc1 $2, $f" #r2 "\n\tsw $2, %2\n\tmfc1 $2, $f" #r3 "\n\tsw $2, %3\n\t"                   \
                         "mfc1 $2, $f" #r4 "\n\tsw $2, %4\n\tmfc1 $2, $f" #r5 "\n\tsw $2, %5\n\t"                   \
                         "mfc1 $2, $f" #r6 "\n\tsw $2, %6\n\tmfc1 $2, $f" #r7 "\n\tsw $2, %7"                       \
                         : "=m"(save[i]), "=m"(save[i + 1]), "=m"(save[i + 2]), "=m"(save[i + 3]),                  \
                           "=m"(save[i + 4]), "=m"(save[i + 5]), "=m"(save[i + 6]), "=m"(save[i + 7])               \
                         :                                                                                          \
                         : "$2")
#define FPR_LOAD8(i, r0, r1, r2, r3, r4, r5, r6, r7)                                                                \
    __asm__ __volatile__("lw $2, %0\n\tmtc1 $2, $f" #r0 "\n\tlw $2, %1\n\tmtc1 $2, $f" #r1 "\n\t"                   \
                         "lw $2, %2\n\tmtc1 $2, $f" #r2 "\n\tlw $2, %3\n\tmtc1 $2, $f" #r3 "\n\t"                   \
                         "lw $2, %4\n\tmtc1 $2, $f" #r4 "\n\tlw $2, %5\n\tmtc1 $2, $f" #r5 "\n\t"                   \
                         "lw $2, %6\n\tmtc1 $2, $f" #r6 "\n\tlw $2, %7\n\tmtc1 $2, $f" #r7                          \
                         :                                                                                          \
                         : "m"(save[i]), "m"(save[i + 1]), "m"(save[i + 2]), "m"(save[i + 3]), "m"(save[i + 4]),    \
                           "m"(save[i + 5]), "m"(save[i + 6]), "m"(save[i + 7])                                     \
                         : "$2")

// The INTC 3 handler (installed by the execution manager's init): calls arg, the timer signal function, with the
// cause, keeping all 32 FPU registers, then syncs and enables interrupts again (DevvyDont: intc_callWithFpuSaved).
int callWithFpuSaved(int cause, void* arg, void* addr)
{
    int save[32];
    FPR_SAVE8(0, 0, 1, 2, 3, 4, 5, 6, 7);
    FPR_SAVE8(8, 8, 9, 10, 11, 12, 13, 14, 15);
    FPR_SAVE8(16, 16, 17, 18, 19, 20, 21, 22, 23);
    FPR_SAVE8(24, 24, 25, 26, 27, 28, 29, 30, 31);
    reinterpret_cast<void (*)(int)>(reinterpret_cast<unsigned int>(arg))(cause);
    FPR_LOAD8(0, 0, 1, 2, 3, 4, 5, 6, 7);
    FPR_LOAD8(8, 8, 9, 10, 11, 12, 13, 14, 15);
    FPR_LOAD8(16, 16, 17, 18, 19, 20, 21, 22, 23);
    FPR_LOAD8(24, 24, 25, 26, 27, 28, 29, 30, 31);
    __asm__ __volatile__("sync\n\tei");
    return 1;
}

#undef FPR_SAVE8
#undef FPR_LOAD8
#endif
#endif

INCLUDE_ASM("bx/ps2main", raiseMainThreadPriority__Fv);
#ifdef SKIP_ASM
void raiseMainThreadPriority()
{
    ChangeThreadPriority(gMainThreadId, 0x65);
}
#endif

INCLUDE_ASM("bx/ps2main", init__16cPS2ExecutionMani);
#ifdef SKIP_ASM
extern int _gp;
// The load thread's id.
extern int gMainThreadId;

void cPS2ExecutionMan::init(int)
{
    Quit = 0;
    Vu0State.save();
    MainThreadId = GetThreadId();
    ThreadParam status;
    memset(&status, 0, sizeof(status));
    ReferThreadStatus(MainThreadId, &status);
    MainThreadPriority = status.currentPriority;

    SemaParam haltParam;
    memset(&haltParam, 0, sizeof(haltParam));
    HaltSema = CreateSema(&haltParam);
    SemaParam wakeupParam;
    memset(&wakeupParam, 0, sizeof(wakeupParam));
    WakeupSema = CreateSema(&wakeupParam);
    Waiting = 0;

    SemaParam sema;
    memset(&sema, 0, sizeof(sema));
    sema.maxCount = 0x400;
    LoadSema = CreateSema(&sema);
    LoadModule = 0;
    ThreadParam thread;
    memset(&thread, 0, sizeof(thread));
    thread.status = 0x10;
    thread.entry = _loadThreadFunc;
    thread.stack = LoadStack;
    thread.stackSize = sizeof(LoadStack);
    thread.initPriority = MainThreadPriority + 1;
    thread.currentPriority = MainThreadPriority + 1;
    thread.gpReg = &_gp;
    thread.attr = 0;
    thread.option = 0;
    int threadId = CreateThread(&thread);
    LoadThreadId = threadId;
    gMainThreadId = threadId;
    StartThread(threadId, this);

    Halting = 0;
    memset(&sema, 0, sizeof(sema));
    sema.maxCount = 0x400;
    TimerSema = CreateSema(&sema);
    memset(&thread, 0, sizeof(thread));
    thread.status = 0x10;
    thread.entry = _timerThreadFunc;
    thread.stack = TimerStack;
    thread.stackSize = sizeof(TimerStack);
    thread.initPriority = MainThreadPriority - 1;
    thread.currentPriority = MainThreadPriority - 1;
    thread.gpReg = &_gp;
    thread.attr = 0;
    thread.option = 0;
    TimerThreadId = CreateThread(&thread);
    StartThread(TimerThreadId, this);

    DisableIntc(INTC_VBLANK_E);
    IntcHandlerId = AddIntcHandler2(INTC_VBLANK_E, callWithFpuSaved, 0, reinterpret_cast<void*>(reinterpret_cast<unsigned int>(_timerFunction)));
    EnableIntc(INTC_VBLANK_E);
}
#endif

INCLUDE_ASM("bx/ps2main", purge__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::purge()
{
    DisableIntc(INTC_VBLANK_E);
    RemoveIntcHandler(INTC_VBLANK_E, IntcHandlerId);
    EnableIntc(INTC_VBLANK_E);
    Quit = 1;
    SignalSema(LoadSema);
    SignalSema(TimerSema);
    SleepThread();
    SleepThread();
    TerminateThread(TimerThreadId);
    DeleteThread(TimerThreadId);
    TerminateThread(LoadThreadId);
    DeleteThread(LoadThreadId);
    DeleteSema(TimerSema);
    DeleteSema(LoadSema);
    DeleteSema(WakeupSema);
    DeleteSema(HaltSema);
}
#endif

INCLUDE_ASM("bx/ps2main", prepause__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::prepause()
{
    if (LoadModule != 0) {
        Vu0State.restore();
    }
}
#endif

INCLUDE_ASM("bx/ps2main", postpause__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::postpause()
{
    if (LoadModule != 0) {
        Vu0State.save();
    }
}
#endif

INCLUDE_ASM("bx/ps2main", wait__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::wait()
{
    Waiting = 1;
    prepause();
    WaitSema(WakeupSema);
    Waiting = 0;
    while (PollSema(WakeupSema) == WakeupSema) {
    }
    postpause();
}
#endif

INCLUDE_ASM("bx/ps2main", wakeup__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::wakeup()
{
    if (Waiting) {
        SignalSema(WakeupSema);
    }
}
#endif

INCLUDE_ASM("bx/ps2main", waitHalt__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::waitHalt()
{
    WaitSema(HaltSema);
}
#endif

INCLUDE_ASM("bx/ps2main", signalHalt__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::signalHalt()
{
    SignalSema(HaltSema);
    while (true) {
        SleepThread();
    }
}
#endif

INCLUDE_ASM("bx/ps2main", halt__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::halt()
{
    Halting = 1;
    int threadId = GetThreadId();
    if (threadId != LoadThreadId) {
        SuspendThread(LoadThreadId);
    }
    if (threadId == MainThreadId) {
        checkHalt(false);
    } else {
        wakeup();
        waitHalt();
    }
}
#endif

INCLUDE_ASM("bx/ps2main", setTimerHz__16cPS2ExecutionMani);
#ifdef SKIP_ASM
void cPS2ExecutionMan::setTimerHz(int hz)
{
}
#endif

INCLUDE_ASM("bx/ps2main", getTimerHz__16cPS2ExecutionMan);
#ifdef SKIP_ASM
int cPS2ExecutionMan::getTimerHz()
{
    return 60;
}
#endif

INCLUDE_ASM("bx/ps2main", _timerFunction__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::_timerFunction()
{
    cPS2ExecutionMan* execMan = static_cast<cPS2ExecutionMan*>(getTheExecutionMan());
    if (!execMan->Halting) {
        iSignalSema(execMan->TimerSema);
    }
}
#endif

INCLUDE_ASM("bx/ps2main", _timerThreadFunc__16cPS2ExecutionManPv);
#ifdef SKIP_ASM
void cPS2ExecutionMan::_timerThreadFunc(void* arg)
{
    cPS2ExecutionMan* execMan = static_cast<cPS2ExecutionMan*>(arg);
    while (true) {
        WaitSema(execMan->TimerSema);
        if (execMan->Quit) {
            break;
        }
        execMan->timerFunction();
    }
    WakeupThread(execMan->MainThreadId);
    SleepThread();
}
#endif

INCLUDE_ASM("bx/ps2main", _loadThreadFunc__16cPS2ExecutionManPv);
#ifdef SKIP_ASM
void cPS2ExecutionMan::_loadThreadFunc(void* arg)
{
    cPS2ExecutionMan* execMan = static_cast<cPS2ExecutionMan*>(arg);
    while (true) {
        WaitSema(execMan->LoadSema);
        if (execMan->Quit) {
            break;
        }
        execMan->LoadModule->load();
        execMan->LoadModule = 0;
    }
    WakeupThread(execMan->MainThreadId);
    SleepThread();
}
#endif

INCLUDE_ASM("bx/ps2main", load__16cPS2ExecutionManP10cAppModule);
#ifdef SKIP_ASM
void cPS2ExecutionMan::load(cAppModule* module)
{
    LoadModule = module;
    SignalSema(LoadSema);
}
#endif

INCLUDE_ASM("bx/ps2main", isLoadDone__16cPS2ExecutionMan);
#ifdef SKIP_ASM
bool cPS2ExecutionMan::isLoadDone()
{
    return LoadModule == 0;
}
#endif

INCLUDE_ASM("bx/ps2main", clearDiscTrayOpened__Fv);
#ifdef SKIP_ASM
void clearDiscTrayOpened()
{
    gDiscTrayOpened = 0;
}
#endif

INCLUDE_ASM("bx/ps2main", discTraySyncTask__Fv);
#ifdef SKIP_ASM
extern int gDiscTrayClearRequest; // set to clear the tray count on the next call
extern int gDiscState[]; // the disc state flags (first word)

// The disc tray sync task systemInit installs (unnamed): clears the tray count when asked, and when the flags show
// the tray moved, notes whether it was opened, clears those flags and calls CDVD_recoverread.
int discTraySyncTask()
{
    int flags = gDiscState[0];
    unsigned int count[2];
    if (gDiscTrayClearRequest) {
        gDiscTrayClearRequest = 0;
        count[0] = 0;
        sceCdTrayReq(SCECdTrayCheck, &count[0]);
    }
    if ((flags & 6) == 6) {
        count[1] = 0;
        sceCdTrayReq(SCECdTrayCheck, &count[1]);
        if (count[1]) {
            gDiscTrayOpened = 1;
        }
        gDiscState[0] &= ~6;
        CDVD_recoverread();
    }
    return 0;
}
#endif

INCLUDE_ASM("bx/ps2main", systemInit__Fv);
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

INCLUDE_ASM("bx/ps2main", main);
#ifdef SKIP_ASM
int main(int argc, char** argv)
{
    systemInit();
    cPS2ExecutionMan* execMan = new ("PS2ExecutionMan", 0, 0) cPS2ExecutionMan;
    return cAppMan::getAppMan()->run(execMan, argc, argv);
}
#endif

INCLUDE_ASM("bx/ps2main", loadExec__FPCciPPc);
#ifdef SKIP_ASM
// Runs another executable from the disc (unnamed): the app manager purges for the load, the drive is reset and
// shut down, the SIF commands stopped, and LoadExecPS2 starts the file.
void loadExec(const char* file, int argc, char** argv)
{
    cAppMan::TheAppMan->loadexecpurge();
    sceCdMmode(SCECdDVD);
    sceCdInit(SCECdINIT);
    sceCdInit(SCECdEXIT);
    sceSifExitCmd();
    LoadExecPS2(file, argc, argv);
}
#endif

INCLUDE_RODATA("bx/ps2main", D_0048DA88);

INCLUDE_RODATA("bx/ps2main", D_0048DA98);

INCLUDE_RODATA("bx/ps2main", D_0048DAA8);

INCLUDE_RODATA("bx/ps2main", D_0048DAB8);

INCLUDE_RODATA("bx/ps2main", D_0048DAC8);

INCLUDE_RODATA("bx/ps2main", D_0048DAD8);

INCLUDE_RODATA("bx/ps2main", D_0048DAE8);

