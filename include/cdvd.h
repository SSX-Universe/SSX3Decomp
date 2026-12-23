#ifndef CDVD_H
#define CDVD_H

// EA realcore's PS2 disc file system state (realcore/file/ps2/cdvd, C).
#include "libcdvd.h"

// The read in progress.
typedef struct {
    /* 0x00 */ int Chunk;     // the bytes of this step
    /* 0x04 */ int Remaining; // the bytes after it
    /* 0x08 */ int Head;      // where the data starts in the sector
    /* 0x0C */ int Sector;
    /* 0x10 */ int Sectors;
    /* 0x14 */ char* Dest;
} tCdRead;

// The CD file system state.
typedef struct {
    /* 0x00 */ int Flags;    // 1: through the sector buffer; 2: reading; 4: failed; 8: wake the reader
    /* 0x04 */ unsigned int Count; // the number of files in the table
    /* 0x08 */ int Thread;   // the reader thread
    /* 0x0C */ int Sema;
    /* 0x10 */ int Retries;  // read retries left
    /* 0x14 */ int Cached;   // the sector in the sector buffer
    /* 0x18 */ int HashSeed; // the seed the table was hashed with
    /* 0x1C */ sceCdRMode ReadMode;
    /* 0x20 */ tCdRead Read;
    /* 0x38 */ char* Table;
    /* 0x3C */ char* Buffer; // the sector buffer
} tCdState;

#ifdef __cplusplus
extern "C" {
#endif

// The CD file system state (bx/ps2main reads its flags).
extern tCdState gDiscState;

#ifdef __cplusplus
}
#endif

#endif /* CDVD_H */
