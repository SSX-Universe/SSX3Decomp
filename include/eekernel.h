#ifndef EEKERNEL_H
#define EEKERNEL_H

// Sony EE kernel library functions (the SDK's eekernel.h). Only what decompiled code uses is declared.
#ifdef __cplusplus
extern "C" {
#endif
void SyncDCache(void* start, void* end);
void InvalidDCache(void* start, void* end);
#ifdef __cplusplus
}
#endif

#endif /* EEKERNEL_H */
