#ifndef EEKERNEL_H
#define EEKERNEL_H

// Sony EE kernel library functions (the SDK's eekernel.h). Only what decompiled code uses is declared.
#ifdef __cplusplus
extern "C" {
#endif
void SyncDCache(void* start, void* end);
void FlushCache(int operation);
void InvalidDCache(void* start, void* end);
int iSignalSema(int semaId);
int DisableIntc(int cause);
int RemoveIntcHandler(int cause, int id);
int DisableDmac(int channel);
int RemoveDmacHandler(int channel, int id);
#ifdef __cplusplus
}
#endif

#endif /* EEKERNEL_H */
