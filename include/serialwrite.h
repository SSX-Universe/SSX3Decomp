#ifndef SERIALWRITE_H
#define SERIALWRITE_H

// Little-endian writers into a byte stream (unnamed, 0x2D21D0..0x2D22D8). Each stores the value at *pp, advances
// *pp past it and returns the number of bytes written.
int writeFloat(unsigned char** pp, float value);
int writeUInt(unsigned char** pp, unsigned int value);
// Writes three floats.
int writeVector3(unsigned char** pp, const float* values);
// Writes four floats.
int writeVector4(unsigned char** pp, const float* values);
// Writes four floats, values[3] first.
int writeQuaternion(unsigned char** pp, const float* values);

#endif /* SERIALWRITE_H */
