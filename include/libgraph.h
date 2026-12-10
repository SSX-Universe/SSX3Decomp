#ifndef LIBGRAPH_H
#define LIBGRAPH_H

// Sony GS library functions (the SDK's libgraph.h). Only what decompiled code uses is declared.

#ifdef __cplusplus
extern "C" {
#endif
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsResetPath(void);
int sceGsResetGraph(short mode, short inter, short omode, short ffmode);

// The GS set-up sceGsResetGraph chose (the SDK's sceGsGParam); only the first fields are declared.
struct sceGsGParam {
    /* 0x0 */ short sceGsInterMode;
    /* 0x2 */ short sceGsOutMode; // 2 for NTSC, 3 for PAL
};
struct sceGsGParam* sceGsGetGParam(void);
#ifdef __cplusplus
}
#endif

#endif /* LIBGRAPH_H */
