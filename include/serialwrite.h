#ifndef SERIALWRITE_H
#define SERIALWRITE_H

// Little-endian writers into a byte stream (unnamed, 0x2D21D0..0x2D22D8). Each stores the value at *pp, advances
// *pp past it and returns the number of bytes written.
int func_002D21D0(unsigned char** pp, float value);
int func_002D2210(unsigned char** pp, unsigned int value);
// Writes three floats.
int func_002D2248(unsigned char** pp, const float* values);
// Writes four floats.
int func_002D22A8(unsigned char** pp, const float* values);
// Writes four floats, values[3] first.
int func_002D2368(unsigned char** pp, const float* values);

#endif /* SERIALWRITE_H */
