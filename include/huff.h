#ifndef HUFF_H
#define HUFF_H

// Stand-in for EA's C Huffman decompression library, until its real header is reconstructed.

#ifdef __cplusplus
extern "C" {
#endif

// Compresses size bytes of source into dest and returns the compressed size (argument order from retail's call).
int HUFF_encode(const void* source, int size, void* dest, int* options);

// Decompresses source into dest and returns the decompressed size (the game passes 0 in the middle).
int HUFF_decode(const void* source, int unknown, void* dest);

// The decoder HUFF_decode forwards to (util/huffread).
int func_002C76C0(const void* source, void* dest);

#ifdef __cplusplus
}
#endif

#endif /* HUFF_H */
