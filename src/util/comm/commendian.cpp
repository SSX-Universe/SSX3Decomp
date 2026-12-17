#include "common.h"
#include "util/comm/commendian.h"
#include "serialwrite.h"
#include "string.h"
#include <string.h>
#include "bx/memman.h"

INCLUDE_RODATA("util/comm/commendian", D_00486768);

INCLUDE_ASM("util/comm/commendian", writeFloat__FPPUcf);
#ifdef SKIP_ASM
int writeFloat(unsigned char** pp, float value)
{
    unsigned int bits = *(unsigned int*)&value;
    unsigned char* p = *pp;
    p[0] = bits;
    p[1] = bits >> 8;
    p[2] = bits >> 16;
    p[3] = bits >> 24;
    *pp += 4;
    return 4;
}
#endif

INCLUDE_ASM("util/comm/commendian", writeUInt__FPPUcUi);
#ifdef SKIP_ASM
int writeUInt(unsigned char** pp, unsigned int value)
{
    unsigned char* p = *pp;
    p[0] = value;
    p[1] = value >> 8;
    p[2] = value >> 16;
    p[3] = value >> 24;
    *pp += 4;
    return 4;
}
#endif

INCLUDE_ASM("util/comm/commendian", writeVector3__FPPUcPCf);
#ifdef SKIP_ASM
int writeVector3(unsigned char** pp, const float* values)
{
    for (int i = 0; i < 3; i++) {
        writeFloat(pp, values[i]);
    }
    return 12;
}
#endif

INCLUDE_ASM("util/comm/commendian", writeVector4__FPPUcPCf);
#ifdef SKIP_ASM
int writeVector4(unsigned char** pp, const float* values)
{
    for (int i = 0; i < 4; i++) {
        writeFloat(pp, values[i]);
    }
    return 16;
}
#endif

INCLUDE_ASM("util/comm/commendian", writeMatrix__FPPUcPCf);
#ifdef SKIP_ASM
// Writes sixteen floats (a 4x4 matrix) and returns the bytes written.
int writeMatrix(unsigned char** pp, const float* values)
{
    for (int i = 0; i < 16; i++) {
        writeFloat(pp, values[i]);
    }
    return 64;
}
#endif

INCLUDE_ASM("util/comm/commendian", writeQuaternion__FPPUcPCf);
#ifdef SKIP_ASM
// Writes four floats, the last one first (a quaternion's w before x, y, z?).
int writeQuaternion(unsigned char** pp, const float* values)
{
    writeFloat(pp, values[3]);
    writeFloat(pp, values[0]);
    writeFloat(pp, values[1]);
    writeFloat(pp, values[2]);
    return 16;
}
#endif

INCLUDE_ASM("util/comm/commendian", put_char__FPPcc);
#ifdef SKIP_ASM
// Writes one byte at a moving cursor and advances it; returns 1.
int put_char(char** cursor, char c)
{
    **cursor = c;
    (*cursor)++;
    return 1;
}
#endif

INCLUDE_ASM("util/comm/commendian", put_string__FPPcPCc);
#ifdef SKIP_ASM
// Writes one byte to the stream (unnamed). Returns the bytes written.
int put_char(char** stream, char value);

// Writes a zero-terminated string to the stream, one byte at a time (unnamed). Returns the bytes written.
int put_string(char** stream, const char* string)
{
    const char* p = string;
    int size = 0;
    for (unsigned int i = 0; i < strlen(string); i++) {
        size += put_char(stream, *p++);
    }
    put_char(stream, 0);
    return size + 1;
}
#endif

INCLUDE_ASM("util/comm/commendian", put_data__FPPcRP14tCommDataBlock);
#ifdef SKIP_ASM
// Writes a word / a byte to the stream (unnamed). Return the bytes written.
int put_char(char** stream, char value);

// Writes a counted byte array to a comm stream (the writer of get_data; unnamed). Returns the bytes written.
int put_data(char** stream, tCommDataBlock*& data)
{
    int size = writeUInt((unsigned char**)stream, data->Count);
    for (unsigned int i = 0; i < data->Count; i++) {
        size += put_char(stream, data->Data[i]);
    }
    return size;
}
#endif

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

INCLUDE_ASM("util/comm/commendian", get_char__FPPcRc);
#ifdef SKIP_ASM
int get_char(char** stream, char& value)
{
    value = **stream;
    (*stream)++;
    return 1;
}
#endif

// The buffer a string is read into before it is copied.
extern char gStringReadBuffer[1000];

INCLUDE_ASM("util/comm/commendian", get_string__FPPcRPc);
#ifdef SKIP_ASM
int get_string(char** stream, char*& value)
{
    char c = 1;
    int length = 0;
    do {
        length += get_char(stream, c);
        gStringReadBuffer[length - 1] = c;
    } while (c != 0 && length < 1000);
    if (length == 1000) {
        gStringReadBuffer[999] = 0;
    }
    value = new ("Comm String", 0x100, 0) char[length];
    strcpy(value, gStringReadBuffer);
    return length;
}
#endif

INCLUDE_ASM("util/comm/commendian", get_data__FPPcRP14tCommDataBlock);
#ifdef SKIP_ASM
// Reads a count followed by that many bytes into a new block. Returns the bytes read.
int get_data(char** cursor, tCommDataBlock*& data)
{
    data = new (D_00486778, 0x100, 0) tCommDataBlock;
    int size = get_uint(cursor, data->Count);
    data->Data = new (D_00486788, 0x100, 0) char[data->Count];
    for (unsigned int i = 0; i < data->Count; i++)
        size += get_char(cursor, data->Data[i]);
    return size;
}
#endif
