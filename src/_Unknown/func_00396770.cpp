#include "common.h"

INCLUDE_ASM("_Unknown/func_00396770", ReadRingEntry);
#ifdef SKIP_ASM
#include "_Unknown/historyring.h"

// Reads the entry that is offset places after the head into the three outputs (unnamed).
extern "C" void ReadRingEntry(tHistoryRing* ring, int offset, t4Vector* outA, t4Vector* outB, tPackedWord* outWord)
{
    int next = ring->Head + 1;
    int index = (offset + next) % ring->Size;
    *outA = ring->VectorsA[index];
    *outB = ring->VectorsB[index];
    *outWord = ring->Words[index];
}
#endif
