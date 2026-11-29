#ifndef UTIL_COMM_COMMENDIAN_H
#define UTIL_COMM_COMMENDIAN_H

#include "vector.h"

// Reads a little-endian value from a byte stream, advances the cursor and returns the number of bytes read.
int get_uint(char** cursor, unsigned int& value);
int get_float(char** stream, float& value);
int get_t3Vector(char** stream, t3Vector& value);
// Reads one byte (see docs/unnamed_symbols.md).
int func_002D2790(char** stream, char& value);
// Reads a zero-terminated string into a newly allocated copy. Returns the bytes read.
int get_string(char** stream, char*& value);

#endif /* UTIL_COMM_COMMENDIAN_H */
