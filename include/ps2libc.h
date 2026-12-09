#ifndef PS2LIBC_H
#define PS2LIBC_H

// EE C library functions that have no names yet (asm only); the first two look like malloc and free.

#ifdef __cplusplus
extern "C" {
#endif

void* func_004188C0(int size);
void func_00418910(void* block);
void func_00409940(void);
void func_003FF4A8(int arg);

#ifdef __cplusplus
}
#endif

#endif /* PS2LIBC_H */
