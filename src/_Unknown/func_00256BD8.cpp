#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00256BD8", NetFree);
#ifdef SKIP_ASM
void NetFree(void* ptr)
{
    delete[] (char*)ptr;
}
#endif
