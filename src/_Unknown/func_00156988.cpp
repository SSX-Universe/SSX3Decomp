#include "common.h"
#include "be/belibrary.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00156988", restoreCharProfile__13cBEProfileLib);
#ifdef SKIP_ASM
extern char D_004C4090[]; // the saved character record (cBEProfileLib::BackupCharProfile in the PSP build)
extern signed char D_004A125C; // which character it is

void cBEProfileLib::restoreCharProfile()
{
    MEM_copy(this + D_004A125C, D_004C4090, 0xF88);
}
#endif
