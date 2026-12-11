#include "common.h"

struct tUnknown0039FB08 {
    int Unknown00[16];
} __attribute__((aligned(16)));

INCLUDE_ASM("_Unknown/func_0039FB08", CopyQuadwords64);
#ifdef SKIP_ASM
// Copies a 64-byte, 16-byte aligned block (four quadwords), such as a matrix (unnamed).
extern "C" void CopyQuadwords64(tUnknown0039FB08* dest, tUnknown0039FB08* src)
{
    *dest = *src;
}
#endif
