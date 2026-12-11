#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E2030", FILE_savez);
#ifdef SKIP_ASM
extern char* hostdevice[];

unsigned int strlen(const char* text);
int strncmp(const char* first, const char* second, unsigned int size);
char* strcpy(char* dest, const char* source);
char* strcat(char* dest, const char* source);
int sceOpen(const char* path, int flags, ...);
int sceWrite(int file, const void* data, int size);
int sceClose(int file);

int FILE_savez(const char* path, const char* data, int size)
{
    char name[0x100];
    int file;
    name[0] = 0;
    if (strncmp(path, hostdevice[0], strlen(hostdevice[0]))) {
        strcpy(name, hostdevice[0]);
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
