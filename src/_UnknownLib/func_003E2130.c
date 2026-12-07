#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E2130", func_003E2130);
#ifdef SKIP_ASM
int FILE_loadatz(const char* name, void* address, int maxsize);
int unpacksizez(const void* src);

// A packed file's unpacked size, read from its header; 0 if it doesn't load.
int func_003E2130(const char* name)
{
    char header[0x80];
    int size;
    if (FILE_loadatz(name, header, sizeof(header))) {
        size = unpacksizez(header);
    } else {
        size = 0;
    }
    return size;
}
#endif
