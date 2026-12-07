#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E1F48", func_003E1F48);
#ifdef SKIP_ASM
extern char* D_00450C50[];

unsigned int strlen(const char* text);
int strncmp(const char* first, const char* second, unsigned int size);
char* strcpy(char* dest, const char* source);
char* strcat(char* dest, const char* source);
int sceOpen(const char* path, int flags, ...);
int sceWrite(int file, const void* data, int size);
int sceClose(int file);

int func_003E1F48(const char* path, const char* data, int size)
{
    char name[0x100];
    int file;
    name[0] = 0;
    if (strncmp(path, D_00450C50[0], strlen(D_00450C50[0]))) {
        strcpy(name, D_00450C50[0]);
    }
    strcat(name, path);
    file = sceOpen(name, 0x602);
    if (file >= 0) {
        do {
            if (size > 0x1000) {
                sceWrite(file, data, 0x1000);
                size -= 0x1000;
                data += 0x1000;
            } else {
                sceWrite(file, data, size);
                size = 0;
            }
        } while (size > 0);
        sceClose(file);
    }
    return file >= 0;
}
#endif
