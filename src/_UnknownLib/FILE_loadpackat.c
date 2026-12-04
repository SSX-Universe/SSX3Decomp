#include "common.h"
// filesys.h is C++-only for now (struct tags without "struct").
char* FILE_loadpackatz(const char* name, void* buffer, int size);

INCLUDE_ASM("_UnknownLib/FILE_loadpackat", FILE_loadpackat);
#ifdef SKIP_ASM
char* FILE_loadpackat(const char* name, void* buffer, int size)
{
    return FILE_loadpackatz(name, buffer, size);
}
#endif
