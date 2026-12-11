#ifndef _UNKNOWN_PATHXSND_H
#define _UNKNOWN_PATHXSND_H

#include "common.h"
#include "snd.h"

// The PATH music system's SND glue (pathxSND_*, PATHI_*). The type names are DevvyDont's (tPathPlayer, tPathBank)
// or descriptive (tPathRequest); the real names aren't known. Member names are descriptive.

// One queued request of a player (size 0xC).
struct tPathRequest {
    /* 0x0 */ int Length;
    /* 0x4 */ int Handle;   // the SND request, or -1
    /* 0x8 */ int Position;
};

// A player slot: an SND stream, or a bank sound (gMusicStreamSlots). Size 0x70.
struct tPathPlayer {
    /* 0x00 */ int Handle;          // the SND stream, or the bank last played from; -1 for none
    /* 0x04 */ int Patch;
    /* 0x08 */ int PendingVolume;   // a volume still to be reached; -1 when there is none
    /* 0x0C */ int Volume;          // the volume last set
    /* 0x10 */ int FxLevel;
    /* 0x14 */ int DryLevel;        // 127 once opened
    /* 0x18 */ int SavedPitch;      // the pitch to restore after a pause
    /* 0x1C */ char Name[0xC];
    /* 0x28 */ const char* PreloadData;
    /* 0x2C */ unsigned int PreloadSize;
    /* 0x30 */ SNDPLAYOPTS Options;
    /* 0x48 */ int Elapsed;
    /* 0x4C */ int Remaining;
    /* 0x50 */ int PositionTotal;
    /* 0x54 */ int Buffered;
    /* 0x58 */ int Busy;
    /* 0x5C */ int CurrentRequest;
    /* 0x60 */ int Status;
    /* 0x64 */ signed char IsBankPlayer; // set when the slot plays a bank sound rather than a stream
    /* 0x65 */ signed char Stopped;
    /* 0x66 */ signed char NumRequests;
    /* 0x67 */ char Unknown67[5];
    /* 0x6C */ tPathRequest* Requests;
};

// A loaded sound bank (gMusicBanks). Size 0x28.
struct tPathBank {
    /* 0x00 */ int Id;
    /* 0x04 */ int Handle;
    /* 0x08 */ int Owner;
    /* 0x0C */ char Unknown0C[0x8];
    /* 0x14 */ void* Memory;      // freed through gpSndFreeHook
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int InUse;
    /* 0x20 */ char Unknown20[0x4];
    /* 0x24 */ int LastPlayTime;  // ms (PATH_milliseconds) when it was last played from; the oldest is freed first
};

#endif
