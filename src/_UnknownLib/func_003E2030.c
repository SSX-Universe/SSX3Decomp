#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E2030", func_003E2030);
#ifdef SKIP_ASM
extern char* D_00450C50[];

unsigned int strlen(const char* text);
int strncmp(const char* first, const char* second, unsigned int size);
char* strcpy(char* dest, const char* source);
char* strcat(char* dest, const char* source);
int sceOpen(const char* path, int flags, ...);
int sceWrite(int file, const void* data, int size);
int sceClose(int file);

int func_003E2030(const char* path, const char* data, int size)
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
                if (sceWrite(file, data, 0x1000) < 0) {
                    return 0;
                }
                size -= 0x1000;
                data += 0x1000;
            } else {
                if (sceWrite(file, data, size) < 0) {
                    return 0;
                }
                size = 0;
            }
        } while (size > 0);
        if (sceClose(file) < 0) {
            return 0;
        }
    }
    return file >= 0;
}
#endif
