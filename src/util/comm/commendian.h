#ifndef UTIL_COMM_COMMENDIAN_H
#define UTIL_COMM_COMMENDIAN_H

#include "vector.h"

// Reads a little-endian value from a byte stream, advances the cursor and returns the number of bytes read.
int get_uint(char** src, unsigned int& data);
int get_float(char** src, float& data);
int get_t3Vector(char** src, t3Vector& data);
// Reads one byte (see docs/unnamed_symbols.md).
int get_char(char** stream, char& value);
// Reads a zero-terminated string into a newly allocated copy. Returns the bytes read.
int get_string(char** stream, char*& value);

// Allocation names "Comm Data Block" and "Comm Data" (rodata still in util/menu).
extern const char D_00486778[];
extern const char D_00486788[];

// A counted byte array read from a comm stream (no source name).
struct tCommDataBlock
{
    tCommDataBlock() : Count(0), Data(0) {}
    /* 0x0 */ unsigned int Count;
    /* 0x4 */ char* Data;
};

int get_data(char** cursor, tCommDataBlock*& data);

#endif /* UTIL_COMM_COMMENDIAN_H */
