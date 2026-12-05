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

#ifdef __cplusplus
}
#endif

#endif /* THREAD_H */
