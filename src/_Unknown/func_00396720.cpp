#include "common.h"
#include "_Unknown/historyring.h"

INCLUDE_ASM("_Unknown/func_00396720", GetRingRecord);
#ifdef SKIP_ASM
// Gives the addresses of the record at (head + 1 + offset) modulo the capacity: the record in both vector tables
// and the matching word.
extern "C" void GetRingRecord(tHistoryRing* self, int offset, char** record, char** record2, char** word)
{
    int head = self->Head + 1;
    int index = (offset + head) % self->Size;
    *record = reinterpret_cast<char*>(self->VectorsA) + index * 0x10;
    *record2 = reinterpret_cast<char*>(self->VectorsB) + index * 0x10;
    *word = reinterpret_cast<char*>(self->Words) + index * 4;
}
#endif
