#ifndef LIBGRAPH_H
#define LIBGRAPH_H

// Sony GS library functions (the SDK's libgraph.h). Only what decompiled code uses is declared.

#ifdef __cplusplus
extern "C" {
#endif
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsResetPath(void);
// void: retail returns without setting v0 on its early path (asm/sce/libgraph/graph001.s), and an int return makes
// the ignored call a call_value whose unused v0 moves the next constant out of v0 (ApplyDisplayMode).
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);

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
