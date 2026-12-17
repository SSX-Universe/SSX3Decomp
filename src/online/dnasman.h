#ifndef ONLINE_DNASMAN_H
#define ONLINE_DNASMAN_H

#include "common.h"

// The four bytes the downloaded configuration is XORed with (small data).
extern char kDNASAuthDecodeKey[];

// The key the library is given (small data).
// Two words, not bytes: the word alignment lets GCC copy it with ldl/ldr straight off gp, as retail does.
struct tDNASKey {
    int Words[2];
};
extern tDNASKey gDNASAuthKey;

// The parameters DirtyDnasStart starts the authentication with. Size 0xA0.
struct tDNASParam {
    /* 0x00 */ char Unknown00[0x48];
    // Descriptive names (Sony's DNAS parameter block; no source names).
    /* 0x48 */ unsigned char* AuthData; // CONFIG.DAT
    /* 0x4C */ int AuthDataSize;
    /* 0x50 */ tDNASKey Key;
    /* 0x58 */ char Unknown58[0x8];
    /* 0x60 */ int KeySize;
    /* 0x64 */ char Unknown64[0x4];
    /* 0x68 */ int Unknown68;
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ char Unknown70[0x4];
    /* 0x74 */ char MACAddress[0x10]; // NetConnMAC()
    /* 0x84 */ char ProductCode[0x10]; // "SLUS_20772"
    /* 0x94 */ int Unknown94;
    /* 0x98 */ int Unknown98;
    /* 0x9C */ int Unknown9C;
};

// What the DNAS library reports once authentication has finished. Size 0x38C.
struct tDNASResult {
    /* 0x000 */ char Unknown000[0x8];
    // Descriptive names: the three parts of the message cFEStateAuthDNAS shows.
    /* 0x008 */ unsigned short Body[0x20];
    /* 0x048 */ unsigned short Footer[0x80];
    /* 0x148 */ unsigned short Title[0x80];
    /* 0x248 */ char Unknown248[0x144];
};

// The object the DNAS authentication screen drives (no source name).
struct tDNASAuth {
    tDNASAuth(); // 0x002561B8
    ~tDNASAuth();
    void reset(); // descriptive name
    void func_00256250(); // empty
    // Starts step 1: loads OVERLAY.DAT.
    void loadOverlay(int unknown); // descriptive name
    // Starts step 4: fills in Param and starts the library.
    void start(); // descriptive name
    // Frees the two loaded files.
    void purge(); // descriptive name
    // Advances the current step (all unnamed; see docs/unnamed_symbols.md).
    void update(); // descriptive name
    // Step 1: AUTH file loaded; passes it to the library and starts loading CONFIG.DAT.
    void loadAuthData(); // descriptive name
    // Step 2: CONFIG.DAT loaded; decodes it.
    void decodeAuthData(); // descriptive name
    // Step 4: waits for the library and copies its result.
    void updateAuth(); // descriptive name
    // Descriptive names: the files are loaded and decoded (step 3 on), and authentication has finished (step 5).
    bool isLoaded() { return State >= 3; }
    bool isFinished() { return State == 5; }

    // State, ElfData and AuthData are named by July 17 asserts ("State != kDNAS_Checking" (4), "!ElfData",
    // "!AuthData"; the allocation tags are the same words). The two sizes have descriptive names.
    /* 0x000 */ int State; // the current step, 0-5
    /* 0x004 */ void* ElfData; // OVERLAY.DAT, the authentication program
    /* 0x008 */ int ElfDataSize;
    /* 0x00C */ unsigned char* AuthData; // CONFIG.DAT
    /* 0x010 */ int AuthDataSize;
    /* 0x014 */ int Unknown14; // passed to DirtyDnasUpdate
    /* 0x018 */ int FileRequest; // the asyncfile request (descriptive name)
    /* 0x01C */ int Authenticated; // set when authentication succeeded (descriptive name)
    /* 0x020 */ int Unknown20;
    /* 0x024 */ tDNASParam Param;
    // Descriptive names: the library's result, and copies of its message.
    /* 0x0C4 */ tDNASResult Result;
    /* 0x450 */ unsigned short Body[0x100];
    /* 0x650 */ unsigned short Footer[0x100];
    /* 0x850 */ unsigned short Title[0x100];
};

#endif /* ONLINE_DNASMAN_H */
