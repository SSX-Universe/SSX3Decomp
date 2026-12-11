#include "common.h"
#include "_Unknown/historyring.h"

INCLUDE_ASM("_Unknown/func_003967D8", ReadRingWord);
#ifdef SKIP_ASM
// Copies the (unaligned) word at (head + 1 + offset) modulo the capacity of the ring buffer GetRingRecord indexes.
extern "C" tPackedWord* ReadRingWord(tPackedWord* dest, tHistoryRing* self, int offset)
{
    int head = self->Head + 1;
    int index = (offset + head) % self->Size;
    *dest = *reinterpret_cast<tPackedWord*>(reinterpret_cast<char*>(self->Words) + index * 4);
    return dest;
}
#endif
