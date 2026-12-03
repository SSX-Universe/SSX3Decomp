#include "common.h"
#include "be/belibrary.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_00156950", backupCharProfile__13cBEProfileLibi);
#ifdef SKIP_ASM
extern char D_004C4090[]; // the saved character record (cBEProfileLib::BackupCharProfile in the PSP build)
extern signed char D_004A125C; // which character it is

void cBEProfileLib::backupCharProfile(int character)
{
    D_004A125C = character;
    MEM_copy(D_004C4090, this + character, 0xF88);
}
#endif
