#ifndef LIBDEV_H
#define LIBDEV_H

// Sony device reset functions (the SDK's libdev.h). Only what decompiled code uses is declared.

#ifdef __cplusplus
extern "C" {
#endif
int sceDevVif0Reset(void);
// Unnamed SDK functions in the same unsplit library code (asm/2FF678.s); cPS2GraphicsMan::Init calls them after
// sceDevVif0Reset. func_003FE690 resets VU0 (sets bit 1 of the VU0 FBRST register).
void func_003FE690(void);
void func_003FEBC0(void);
#ifdef __cplusplus
}
#endif

#endif /* LIBDEV_H */
