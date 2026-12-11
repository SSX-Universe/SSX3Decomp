#include "common.h"

INCLUDE_ASM("_Unknown/func_002AE1F0", pathxSND_clearbank);
#ifdef SKIP_ASM
#include <string.h>

// Clears a 0x28-byte sound-server record and marks its first three words unused (-1). C: part of the sound
// server's C code.
extern "C" void pathxSND_clearbank(int* record)
{
    memset(record, 0, 0x28);
    record[2] = -1;
    record[1] = -1;
    record[0] = -1;
}
#endif
