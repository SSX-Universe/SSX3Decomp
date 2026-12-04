#ifndef MUTEX_H
#define MUTEX_H

// Stand-in for EA's C mutex library (MUTEX_*), until its real header is reconstructed.

// A kernel mutex. Size 0x10.
struct MUTEX {
    /* 0x0 */ int reserved[4];
};

#ifdef __cplusplus
extern "C" {
#endif

int MUTEX_create(MUTEX* mutex); // returns 0
void MUTEX_destroy(MUTEX* mutex);
void MUTEX_lock(MUTEX* mutex);
void MUTEX_unlock(MUTEX* mutex);

#ifdef __cplusplus
}
#endif

#endif /* MUTEX_H */
