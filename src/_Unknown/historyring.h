#ifndef _UNKNOWN_HISTORYRING_H
#define _UNKNOWN_HISTORYRING_H

#include "common.h"
#include "vector.h"

// An unaligned four-byte word of a tHistoryRing (the real name isn't known).
struct tPackedWord {
    int Value;
} __attribute__((packed));

// The owner of a ring of 0x10-byte records read by GetRingRecord, ReadRingEntry and ReadRingWord (the real name
// isn't known): two vector tables and a table of words, indexed from the head. Only these members are known.
struct tHistoryRing {
    /* 0x000 */ char Unknown000[0x178];
    /* 0x178 */ int Size; // the capacity
    /* 0x17C */ int Head;
    /* 0x180 */ char Unknown180[0x20];
    /* 0x1A0 */ t4Vector* VectorsA;
    /* 0x1A4 */ t4Vector* VectorsB;
    /* 0x1A8 */ char Unknown1A8[0x5C];
    /* 0x204 */ tPackedWord* Words;
};

#endif
