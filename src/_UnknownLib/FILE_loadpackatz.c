#include "common.h"
#include "filesys.h"
#include "refpack.h"
// realmem.h is C++-only for now (struct tags without "struct").
void MEM_copy(void* dest, const void* source, int count);

INCLUDE_ASM("_UnknownLib/FILE_loadpackatz", FILE_loadpackatz);
#ifdef SKIP_ASM
// Loads a file, unpacking it if it is packed, into the caller's buffer (at most size bytes when size is
// positive). Returns the number of bytes copied.
int FILE_loadpackatz(const char* name, void* buffer, int size)
{
    int fileSize;
    char* file = FILE_loadsizez(name, &fileSize, 0x100);
    int unpackedSize;
    char* unpacked;
    if (file == 0) {
        return 0;
    }
    unpackedSize = unpacksizez(file);
    if (fileSize > 0 && unpackedSize > 0) {
        unpacked = gFileSysOpts.malloc(name, unpackedSize, 0x100);
        if (unpacked != 0 && unpackz(file, unpacked) == 0) {
            gFileSysOpts.free(unpacked);
            unpacked = 0;
        }
        gFileSysOpts.free(file);
        if (unpacked == 0) {
            return 0;
        }
        fileSize = unpackedSize;
        file = unpacked;
    }
    if (size > 0 && size < fileSize) {
        fileSize = size;
    }
    MEM_copy(buffer, file, fileSize);
    gFileSysOpts.free(file);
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
    return fileSize;
}
#endif
