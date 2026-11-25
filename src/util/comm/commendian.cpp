#include "common.h"
#include "util/comm/commendian.h"

INCLUDE_ASM("util/comm/commendian", get_float__FPPcRf);
#ifdef SKIP_ASM
// Reads a little-endian float from the byte stream and advances the cursor. Returns the bytes read.
int get_float(char** stream, float& value)
{
    const unsigned char* bytes = (const unsigned char*)*stream;
    union {
        unsigned int bits;
        float number;
    } word;
    word.bits = (bytes[3] << 24) | (bytes[2] << 16) | (bytes[1] << 8) | bytes[0];
    value = word.number;
    *stream += 4;
    return 4;
}
#endif

INCLUDE_ASM("util/comm/commendian", get_uint__FPPcRUi);
#ifdef SKIP_ASM
int get_uint(char** cursor, unsigned int& value)
{
    unsigned char* bytes = (unsigned char*)*cursor;
    value = (bytes[3] << 24) | (bytes[2] << 16) | (bytes[1] << 8) | bytes[0];
    *cursor += 4;
    return 4;
}
#endif

INCLUDE_ASM("util/comm/commendian", get_t3Vector);

