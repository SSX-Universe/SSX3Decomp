#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DBAC8", func_003DBAC8);
#ifdef SKIP_ASM
// The 16-bit value at value minus the little-endian one at bytes.
int func_003DBAC8(const unsigned short* value, const unsigned char* bytes)
{
    return *value - ((bytes[1] << 8) | bytes[0]);
}
#endif
