#ifndef LIBDMA_H
#define LIBDMA_H

// Sony DMA library functions (the SDK's libdma.h). Only what decompiled code uses is declared.

#ifdef __cplusplus
extern "C" {
#endif
struct sceDmaChan; // a DMA channel's registers (not laid out here)
struct sceDmaChan* sceDmaGetChan(int id);
int sceDmaReset(int mode);
#ifdef __cplusplus
}
#endif

#endif /* LIBDMA_H */
