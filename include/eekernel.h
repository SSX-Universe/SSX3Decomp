#ifndef EEKERNEL_H
#define EEKERNEL_H

// Sony EE kernel library functions (the SDK's eekernel.h). Only what decompiled code uses is declared.

// The SDK's 128-bit quadword type (eetypes.h, included by eekernel.h): loads and stores compile to lq/sq.
typedef unsigned int u_long128 __attribute__((mode(TI)));

// Interrupt causes for AddIntcHandler, EnableIntc and DisableIntc (the SDK's names and values).
#define INTC_GS 0
#define INTC_SBUS 1
#define INTC_VBLANK_S 2
#define INTC_VBLANK_E 3
#define INTC_VIF0 4
#define INTC_VIF1 5
#define INTC_VU0 6
#define INTC_VU1 7
#define INTC_IPU 8
#define INTC_TIM0 9
#define INTC_TIM1 10
#define INTC_TIM2 11
#ifdef __cplusplus
extern "C" {
#endif
// The end of the program's heap (the kernel's EndOfHeap).
void* EndOfHeap(void);
void SyncDCache(void* start, void* end);
void FlushCache(int operation);
void iFlushCache(int operation);
void InvalidDCache(void* start, void* end);
int iSignalSema(int semaId);
int iWakeupThread(int threadId);
void ExitDeleteThread(void);
struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};
struct ThreadParam {
    int status;
    void (*entry)(void* arg);
    void* stack;
    int stackSize;
    void* gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};
int CreateSema(struct SemaParam* param);
int DeleteSema(int semaId);
int SignalSema(int semaId);
int WaitSema(int semaId);
int PollSema(int semaId);
int CreateThread(struct ThreadParam* param);
int DeleteThread(int threadId);
int StartThread(int threadId, void* arg);
int TerminateThread(int threadId);
int iTerminateThread(int threadId);
int ChangeThreadPriority(int threadId, int priority);
int iChangeThreadPriority(int threadId, int priority);
// The linker's $gp value, for ThreadParam.gpReg.
extern int _gp;
int SuspendThread(int threadId);
int SleepThread(void);
int WakeupThread(int threadId);
int GetThreadId(void);
int SetAlarm(unsigned short time, void (*handler)(int, unsigned short, void*), void* common);
int ReferThreadStatus(int threadId, struct ThreadParam* status);
int iReferThreadStatus(int threadId, struct ThreadParam* status);
int RotateThreadReadyQueue(int priority);
int iRotateThreadReadyQueue(int priority);
int EnableIntc(int cause);
int AddIntcHandler2(int cause, int (*handler)(int cause, void* arg, void* addr), int next, void* arg);
int DisableIntc(int cause);
int AddIntcHandler(int cause, int (*handler)(int cause), int next);
int AddDmacHandler(int channel, int (*handler)(int channel), int next);
int EnableDmac(int channel);
int RemoveIntcHandler(int cause, int id);
int DisableDmac(int channel);
int AddDmacHandler2(int channel, int (*handler)(int channel, void* arg, void* addr), int next, void* arg);
int RemoveDmacHandler(int channel, int id);
// Replaces the running program with another executable.
void LoadExecPS2(const char* file, int argc, char** argv);
#ifdef __cplusplus
}
#endif

#endif /* EEKERNEL_H */
