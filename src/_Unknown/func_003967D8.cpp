#include "common.h"

struct tUnknown003967D8 {
    char Unknown000[0x178];
    int Unknown178;
    int Unknown17C;
    char Unknown180[0x84];
    char* Unknown204;
};

struct tUnknownPackedWord {
    int value;
} __attribute__((packed));

INCLUDE_ASM("_Unknown/func_003967D8", func_003967D8);
#ifdef SKIP_ASM
// Copies the (unaligned) word at (head + 1 + offset) modulo the capacity of the ring buffer func_00396720 indexes.
extern "C" tUnknownPackedWord* func_003967D8(tUnknownPackedWord* dest, tUnknown003967D8* self, int offset)
{
    int head = self->Unknown17C + 1;
    int index = (offset + head) % self->Unknown178;
    *dest = *reinterpret_cast<tUnknownPackedWord*>(self->Unknown204 + index * 4);
    return dest;
}
#endif
