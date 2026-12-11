#include "common.h"
#include "filesys.h"

INCLUDE_ASM("_UnknownLib/func_003DE910", FILESYS_setmemcallbacks);
#ifdef SKIP_ASM
// Sets the file system's memory hooks.
void FILESYS_setmemcallbacks(char* (*malloc)(const char* name, int size, int memtype), int (*free)(void* address)) {
    gFileSysOpts.malloc = malloc;
    gFileSysOpts.free = free;
}
#endif
