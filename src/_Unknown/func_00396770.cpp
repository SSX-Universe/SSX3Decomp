#include "common.h"

INCLUDE_ASM("_Unknown/func_00396770", ReadRingEntry);
#ifdef SKIP_ASM
#include "vector.h"
// A ring of entries the unnamed owner keeps (size at 0x178, head at 0x17C, two vector tables and a table of
// four-byte entries).
struct tUnknownRing {
    char Unknown00[0x178];
    /* 0x178 */ int Size;
    /* 0x17C */ int Head;
    char Unknown180[0x20];
    /* 0x1A0 */ t4Vector* VectorsA;
    /* 0x1A4 */ t4Vector* VectorsB;
    char Unknown1A8[0x5C];
    /* 0x204 */ char (*Words)[4];
};
struct tUnknownRingWord {
    char bytes[4];
};

// Reads the entry that is offset places after the head into the three outputs (unnamed).
extern "C" void ReadRingEntry(tUnknownRing* ring, int offset, t4Vector* outA, t4Vector* outB, tUnknownRingWord* outWord)
{
    int next = ring->Head + 1;
    int index = (offset + next) % ring->Size;
    *outA = ring->VectorsA[index];
    *outB = ring->VectorsB[index];
    *outWord = reinterpret_cast<tUnknownRingWord*>(ring->Words)[index];
}
#endif
