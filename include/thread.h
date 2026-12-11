#ifndef THREAD_H
#define THREAD_H

// EA realcore threads (C library).
#ifdef __cplusplus
extern "C" {
#endif

// A thread (PSP type; the PSP keeps the kernel thread id in reserved[1]). Size 0x8.
typedef struct THREAD {
    int reserved[2];
} THREAD;

void THREAD_yieldticks(int ticks);
// Gives up the processor for ms milliseconds, or with 0 just lets other threads of the same priority run (PSP name).
void THREAD_yield(int ms);
// Whether the calling thread is thread: null means the main thread (ASYNCFILE_restore passes 0), (THREAD*)-1 any
// thread.
int THREAD_iscurrent(THREAD* thread);

// Names from the PSP build and FIFA 2005's threads object (THREAD_testexit is FIFA's only).
void THREAD_init(void);
// Creates and starts a thread running entry(arg); returns whether it was created.
int THREAD_createparam(THREAD* thread, void (*entry)(void* arg), void* arg, void* stack, int stackSize, int priority);
int THREAD_destroy(THREAD* thread);
// Null means the main thread, (THREAD*)-1 the calling thread. Returns 1.
int THREAD_setpriority(THREAD* thread, int priority);
// Whether the thread has ended.
int THREAD_testexit(THREAD* thread);
// Waits up to ticks timer ticks (0 = for ever) for the thread to end; returns whether it has.
int THREAD_waitexit(THREAD* thread, int ticks);
// Unnamed (in no symbol table): calls THREAD_destroy; ends the calling thread (ExitDeleteThread).
int THREAD_release(THREAD* thread);
// Unnamed: undoes THREAD_init; THREAD_createparam with a null argument; a thread's current priority.
void THREAD_restore(void);
int THREAD_create(THREAD* thread, void (*entry)(void* arg), void* stack, int stackSize, int priority);
int THREAD_getpriority(THREAD* thread);
void THREAD_exit(void);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_H */
