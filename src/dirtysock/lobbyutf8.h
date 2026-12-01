#ifndef DIRTYSOCK_LOBBYUTF8_H
#define DIRTYSOCK_LOBBYUTF8_H

#ifdef __cplusplus
extern "C" {
#endif

// DirtySock's UTF-8 helpers (the lobbyutf8 unit, still asm). Only what decompiled code calls is declared.
int Utf8DecodeToUCS2(unsigned short* dest, int destSize, const char* src);

#ifdef __cplusplus
}
#endif

#endif /* DIRTYSOCK_LOBBYUTF8_H */
