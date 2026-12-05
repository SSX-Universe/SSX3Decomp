#include "common.h"
#include "filesys.h"

INCLUDE_ASM("_UnknownLib/FILE_loadpackat", FILE_loadpackat);
#ifdef SKIP_ASM
int FILE_loadpackat(const char* name, void* buffer, int size)
{
    return FILE_loadpackatz(name, buffer, size);
}
#endif
