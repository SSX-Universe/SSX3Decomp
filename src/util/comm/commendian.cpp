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

INCLUDE_ASM("util/comm/commendian", get_t3Vector__FPPcR8t3Vector);
#ifdef SKIP_ASM
// Reads the three components of a vector. Returns the bytes read.
int get_t3Vector(char** stream, t3Vector& value)
{
    t3Vector result;
    int size = 0;
    for (int i = 0; i < 3; i++) {
        size += get_float(stream, (&result.x)[i]);
    }
    value = result;
    return size;
}
#endif

INCLUDE_ASM("util/comm/commendian", get_t4Vector__FPPcPf);
#ifdef SKIP_ASM
// Reads four floats from the stream into values; returns the bytes read (unnamed).
int get_t4Vector(char** stream, float* values)
{
    int size = 0;
    for (int i = 0; i < 4; i++) {
        size += get_float(stream, values[i]);
    }
    return size;
}
#endif

INCLUDE_ASM("util/comm/commendian", get_t4Matrix__FPPcPf);
#ifdef SKIP_ASM
// Reads sixteen floats from the stream into values (a matrix); returns the bytes read (unnamed).
int get_t4Matrix(char** stream, float* values)
{
    int size = 0;
    for (int i = 0; i < 16; i++) {
        size += get_float(stream, values[i]);
    }
    return size;
}
#endif

INCLUDE_ASM("util/comm/commendian", get_tQuaternion__FPPcR11tQuaternion);
#ifdef SKIP_ASM
// Reads a quaternion, w first, from a comm stream (unnamed). Returns the bytes read.
int get_tQuaternion(char** stream, tQuaternion& value)
{
    float w, x, y, z;
    int size = get_float(stream, w);
    size += get_float(stream, x);
    size += get_float(stream, y);
    size += get_float(stream, z);
    value = tQuaternion(w, x, y, z);
    return size;
}
#endif
