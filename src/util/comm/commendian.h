#ifndef UTIL_COMM_COMMENDIAN_H
#define UTIL_COMM_COMMENDIAN_H

// Reads a little-endian value from a byte stream, advances the cursor and returns the number of bytes read.
int get_uint(char** cursor, unsigned int& value);

#endif /* UTIL_COMM_COMMENDIAN_H */
