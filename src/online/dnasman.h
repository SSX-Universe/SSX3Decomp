#ifndef ONLINE_DNASMAN_H
#define ONLINE_DNASMAN_H

#include "common.h"

// The four bytes the downloaded configuration is XORed with (small data).
extern const char D_004A2EE8[];

// What the DNAS library reports once authentication has finished. Size 0x38C.
struct tUnknownDNASResult {
    /* 0x000 */ char Unknown000[0x8];
    /* 0x008 */ unsigned short Unknown008[0x20];
    /* 0x048 */ unsigned short Unknown048[0x80];
    /* 0x148 */ unsigned short Unknown148[0x80];
    /* 0x248 */ char Unknown248[0x144];
};

// The object the DNAS authentication screen drives (no source name).
struct tUnknownDNASAuth {
    ~tUnknownDNASAuth();
    // Frees the two loaded files.
    void func_002563A8();
    // Advances the current step (all unnamed; see docs/unnamed_symbols.md).
    void func_002563F8();
    // Step 1: AUTH file loaded; passes it to the library and starts loading CONFIG.DAT.
    void func_00256460();
    // Step 2: CONFIG.DAT loaded; decodes it.
    void func_00256510();
    // Step 4: waits for the library and copies its result.
    void func_002565E0();

    /* 0x000 */ int Unknown00; // the current step, 0-5
    /* 0x004 */ void* Unknown04; // the authentication data file
    /* 0x008 */ int Unknown08; // its size
    /* 0x00C */ unsigned char* Unknown0C; // CONFIG.DAT
    /* 0x010 */ int Unknown10; // its size
    /* 0x014 */ int Unknown14; // passed to func_003FD100
    /* 0x018 */ int Unknown18; // the asyncfile request
    /* 0x01C */ int Unknown1C; // set when authentication succeeded
    /* 0x020 */ char Unknown20[0xA4];
    /* 0x0C4 */ tUnknownDNASResult Unknown0C4;
    /* 0x450 */ unsigned short Unknown450[0x100];
    /* 0x650 */ unsigned short Unknown650[0x100];
    /* 0x850 */ unsigned short Unknown850[0x100];
};

#endif /* ONLINE_DNASMAN_H */
