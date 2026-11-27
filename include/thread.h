#ifndef THREAD_H
#define THREAD_H

// EA realcore threads (C library).
#ifdef __cplusplus
extern "C" {
#endif

void THREAD_yieldticks(int ticks);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_H */
