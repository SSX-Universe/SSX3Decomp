#include "common.h"

// A ring buffer of 0x10-byte records with a parallel array of words (0x178 = capacity, 0x17C = head index).
struct tUnknown00396720 {
    char Unknown000[0x178];
    int Unknown178;
    int Unknown17C;
    char Unknown180[0x20];
    char* Unknown1A0;
    char* Unknown1A4;
    char Unknown1A8[0x5C];
    char* Unknown204;
};

INCLUDE_ASM("_Unknown/func_00396720", func_00396720);
#ifdef SKIP_ASM
// Gives the addresses of the record at (head + 1 + offset) modulo the capacity: the 0x10-byte record's first two
// fields and the matching word.
extern "C" void func_00396720(tUnknown00396720* self, int offset, char** record, char** record2, char** word)
{
    int head = self->Unknown17C + 1;
    int index = (offset + head) % self->Unknown178;
    *record = self->Unknown1A0 + index * 0x10;
    *record2 = self->Unknown1A4 + index * 0x10;
    *word = self->Unknown204 + index * 4;
}
#endif
