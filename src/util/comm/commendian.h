#ifndef UTIL_COMM_COMMENDIAN_H
#define UTIL_COMM_COMMENDIAN_H

#include "vector.h"

// Reads a little-endian value from a byte stream, advances the cursor and returns the number of bytes read.
int get_uint(char** cursor, unsigned int& value);
int get_float(char** stream, float& value);
int get_t3Vector(char** stream, t3Vector& value);

#endif /* UTIL_COMM_COMMENDIAN_H */
