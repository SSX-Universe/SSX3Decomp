#ifndef LIBDEV_H
#define LIBDEV_H

// Sony device reset functions (the SDK's libdev.h). Only what decompiled code uses is declared.

#ifdef __cplusplus
extern "C" {
#endif
int sceDevVif0Reset(void);
// libdev's VU resets (asm/2FF678.s; the object did not match the 2.5.x archives, so the names come from the SDK's libdev
// API and the code): sceDevVu0Reset sets FBRST bit 1 (RST0), sceDevVu1Reset bit 9 (RST1). cPS2GraphicsMan::Init calls
// them after sceDevVif0Reset.
void sceDevVu0Reset(void);
void sceDevVu1Reset(void);
#ifdef __cplusplus
}
#endif

#endif /* LIBDEV_H */
