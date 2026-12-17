#ifndef BX_PS2MAIN_H
#define BX_PS2MAIN_H

#pragma interface

#include "bx/appman.h"
#include "eekernel.h"

// Boot-time system setup (PSP name).
void systemInit();

struct tIopLoader;
// The loader systemInit and initOnline use (unnamed gp data).
extern tIopLoader* gpIopLoader;

// Loads IOP modules from the disc (placeholder name; the PS2 build only).
struct tIopLoader {
    tIopLoader() { gpIopLoader = this; }
    // Loads name with args (argLength bytes, NUL-separated); retries on failure when retry is set.
    // Returns the module's result, negative on failure.
    int loadModule(const char* name, int retry, int argLength, const char* args); // descriptive name
    // Writes the modules folder ("cdrom0:\\DATA\\MODULES\\") into path (unnamed; doesn't use this).
    void getModuleFolder(char* path); // descriptive name
    // Builds a module's full path (unnamed).
    void getModulePath(char* path, const char* name); // descriptive name
    // Resets the IOP side (heap, CD and file system) and loads the modules ResetIopAndLoadModules knows (unnamed).
    void init(); // descriptive name
    // Stops and unloads the module with this id (unnamed; doesn't use this).
    void unloadModule(int moduleId); // descriptive name
    // Loads one more module (its name is at 0x0048D9E8).
    void loadMsifRpc(); // descriptive name
    // Shuts down the multi-thread SIF RPC (the counterpart of loadMsifRpc's MSIFRPC.IRX; no caller found).
    void exitMsifRpc(); // descriptive name
    // Starts a module looked up by name, behind a semaphore (doesn't use this).
    void startPowerOffThread();
};

// Resets the IOP side and loads the modules the loader knows (descriptive name).
void ResetIopAndLoadModules(tIopLoader* loader);
// The loader systemInit and initOnline use (unnamed gp data).
extern tIopLoader* gpIopLoader;

// Save area for the VU0 registers (placeholder name). Size 0x210.
struct tVu0State {
    // Saves the VU0 registers.
    void save(); // descriptive name
    // Restores them.
    void restore(); // descriptive name

    char Unknown000[0x210];
};

#ifdef __cplusplus
extern "C" {
#endif
// Recreates the VU0 MAC flags from flags, keeping vf1 and vf2 (a C unit; unnamed).
void RestoreVu0MacFlags(int flags);
#ifdef __cplusplus
}
#endif

// Interrupt handler: saves the FPU registers and calls the function passed as its argument.
int callWithFpuSaved(int cause, void* arg, void* addr);

// The PS2 execution manager; the name is its allocation tag, "PS2ExecutionMan" (PSP: cPSPExecutionMan;
// the July 17 prototype has cPS2ExecutionMan). It runs a timer thread, signalled from an interrupt
// handler, and a thread that runs a module's load(). Size 0x142C0.
class cPS2ExecutionMan : public cExecutionMan {
public:
    virtual ~cPS2ExecutionMan();
    virtual void init(int hz);
    virtual void purge();
    // Sleeps the main thread until wakeup().
    virtual void wait();
    virtual void wakeup();
    virtual unsigned int getCurrentThreadId();
    virtual void setTimerHz(int hz);
    virtual int getTimerHz();
    // Starts loading the module on the load thread.
    virtual void load(cAppModule* module);
    virtual bool isLoadDone();
    virtual void prepause();
    virtual void postpause();
    virtual void halt();
    virtual void signalHalt();
    void waitHalt();
    // The interrupt handler's callback; signals the timer thread (PSP name: the PSP's static
    // cPSPExecutionMan::_timerFunction does the same).
    static void _timerFunction();
    // The timer thread and the load thread. PSP names; the PSP has them as free functions
    // (_timerThreadFunc, _loadThreadFunc in bx/pspmain.cpp, after _timerFunction).
    static void _timerThreadFunc(void* arg);
    static void _loadThreadFunc(void* arg);

    /* 0x0000C */ int HaltSema;
    /* 0x00010 */ int MainThreadId;
    /* 0x00014 */ int MainThreadPriority;
    /* 0x00018 */ int WakeupSema;
    /* 0x0001C */ int Waiting;
    /* 0x00020 */ volatile int Quit; // set by purge() to end the two threads
    /* 0x00024 */ char Unknown00024[0xC];
    /* 0x00030 */ char TimerStack[0x4000];
    /* 0x04030 */ int TimerThreadId;
    /* 0x04034 */ int TimerSema;
    /* 0x04038 */ volatile int Halting; // read by the interrupt handler
    /* 0x0403C */ char Unknown0403C[0x4];
    /* 0x04040 */ char LoadStack[0x10000];
    /* 0x14040 */ int LoadThreadId;
    /* 0x14044 */ int LoadSema;
    /* 0x14048 */ cAppModule* volatile LoadModule; // shared with the load thread
    /* 0x1404C */ char Unknown1404C[0x34];
    /* 0x14080 */ tVu0State Vu0State;
    /* 0x14290 */ int IntcHandlerId;
    /* 0x14294 */ char Unknown14294[0x2C];
};

// Inline bodies (their out-of-line copies are in inline/ps2main_320AD8).
inline cPS2ExecutionMan::~cPS2ExecutionMan()
{
}

inline unsigned int cPS2ExecutionMan::getCurrentThreadId()
{
    return GetThreadId();
}

#endif /* BX_PS2MAIN_H */
