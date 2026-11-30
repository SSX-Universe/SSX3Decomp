#ifndef LIBPAD_H
#define LIBPAD_H

// The PS2 pad library. Only what decompiled code uses is declared.
#ifdef __cplusplus
extern "C" {
#endif

// Closes a pad port (unnamed; see docs/unnamed_symbols.md).
int func_003FF8F0(int port, int slot);

#ifdef __cplusplus
}
#endif

#endif /* LIBPAD_H */
