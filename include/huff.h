#ifndef HUFF_H
#define HUFF_H

// EA Canada's Huffman codex (util/huffread, util/huffwrite); the C entry points.

#ifdef __cplusplus
extern "C" {
#endif

// Compresses size bytes of source into dest and returns the compressed size (argument order from retail's call).
int HUFF_encode(const void* source, int size, void* dest, int* options);

// Decompresses source into dest and returns the decompressed size (the game passes 0 in the middle).
int HUFF_decode(const void* source, int unknown, void* dest);

struct CODEXABOUT;
CODEXABOUT* HUFF_about();
int HUFF_is(const void* compresseddata);
int HUFF_size(const void* compresseddata);

#ifdef __cplusplus
}
#endif

#endif /* HUFF_H */
