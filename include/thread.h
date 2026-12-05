#ifndef THREAD_H
#define THREAD_H

// EA realcore threads (C library).
#ifdef __cplusplus
extern "C" {
#endif

void THREAD_yieldticks(int ticks);
// Nonzero when the caller runs on the given thread (ASYNCFILE_restore passes 0).
int THREAD_iscurrent(int thread);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_H */
