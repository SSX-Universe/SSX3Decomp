#ifndef REFPACK_H
#define REFPACK_H

// Stand-in for EA's C compression library (unpack, unpacksize...), until its real header is reconstructed.
// Prototypes from the PSP build's debug info.

#ifdef __cplusplus
extern "C" {
#endif

int unpack(const void* src, void* dst);

#ifdef __cplusplus
}
#endif

#endif /* REFPACK_H */
