#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DBAC8", compare);
#ifdef SKIP_ASM
// The 16-bit value at value minus the little-endian one at bytes.
int compare(const unsigned short* value, const unsigned char* bytes)
{
    return *value - ((bytes[1] << 8) | bytes[0]);
}
#endif
