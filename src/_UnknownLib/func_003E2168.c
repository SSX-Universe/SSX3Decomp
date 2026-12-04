#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E2168", func_003E2168);
#ifdef SKIP_ASM
int FILE_loadatz(const char* name, void* address, int maxsize);
int unpacksizez(const void* src);

// The unpacked size of a (possibly packed) file, from its first 0x80 bytes.
int func_003E2168(const char* name) {
    char header[0x80];

    FILE_loadatz(name, header, 0x80);
    return unpacksizez(header);
}
#endif
