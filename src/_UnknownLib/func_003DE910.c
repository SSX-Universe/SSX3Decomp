#include "common.h"
#include "filesys.h"

INCLUDE_ASM("_UnknownLib/func_003DE910", func_003DE910);
#ifdef SKIP_ASM
// Sets the file system's memory hooks.
void func_003DE910(char* (*malloc)(const char* name, int size, int memtype), int (*free)(void* address)) {
    gFileSysOpts.malloc = malloc;
    gFileSysOpts.free = free;
}
#endif
