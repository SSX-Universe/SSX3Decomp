#include "common.h"
#include "filesys.h"
#include "realmem.h"
#include "refpack.h"

INCLUDE_ASM("realcore/file/cmn/loadpack", FILE_loadpackz);
#ifdef SKIP_ASM
// Loads a packed file and unpacks it into a new buffer. A file that isn't packed comes back as loaded.
char* FILE_loadpackz(const char* name, int memFlags)
{
    int size;
    int flags = memFlags ^ 0x100;
    char* file = FILE_loadsizez(name, &size, flags);
    char* packed;
    char* result;
    int unpackedSize;
    if (file == 0) {
        return 0;
    }
    unpackedSize = unpacksizez(file);
    if (size == 0 || unpackedSize == 0) {
        return file;
    }
    packed = gFileSysOpts.malloc(name, size, flags);
    if (packed == 0) {
        gFileSysOpts.free(file);
        return 0;
    }
    MEM_copy(packed, file, size);
    gFileSysOpts.free(file);
    result = gFileSysOpts.malloc(name, unpackedSize, memFlags);
    if (result != 0 && unpackz(packed, result) == 0) {
        gFileSysOpts.free(result);
        result = 0;
    }
    gFileSysOpts.free(packed);
    // Write back and invalidate the data cache (hand-written in retail).
    asm volatile(".set push\n"
                 ".set noreorder\n"
                 "addiu $8, $0, 0x0\n"
                 "1:\n"
                 "sync\n"
                 "cache 0x14, 0x0($8)\n"
                 "sync\n"
                 "cache 0x14, 0x1($8)\n"
                 "sync\n"
                 "addiu $8, $8, 0x40\n"
                 "slti $9, $8, 0x1000\n"
                 "bnez $9, 1b\n"
                 "nop\n"
                 "nop\n"
                 ".set pop"
                 :
                 :
                 : "$8", "$9");
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/loadpack", FILE_loadpack);
#ifdef SKIP_ASM
char* FILE_loadpack(const char* name, int memFlags)
{
    return FILE_loadpackz(name, memFlags);
}
#endif
