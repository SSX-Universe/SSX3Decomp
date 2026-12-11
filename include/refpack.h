#ifndef REFPACK_H
#define REFPACK_H

// Stand-in for EA's C compression library (unpack, unpacksize...), until its real header is reconstructed.
// Prototypes from the PSP build's debug info.

#ifdef __cplusplus
extern "C" {
#endif

// The unpacked size of packed data, or 0 if it is not packed.
int unpacksizez(const void* src);
// The unpacked size of packed data (calls unpacksizez).
int unpacksize(const void* src);
int unpackz(const void* src, void* dst);
int unpack(const void* src, void* dst);
// Stores the unpacked size of packed data in size; returns 0 if it is not packed.
int sizerefpack(const void* src, int* size);

#ifdef __cplusplus
}
#endif

#endif /* REFPACK_H */
