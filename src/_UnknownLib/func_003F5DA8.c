#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F5DA8", func_003F5DA8);
#ifdef SKIP_ASM
extern int D_00525F80[];
extern char D_00497038[];
extern char D_00497048[];

char* strcpy(char* dest, const char* source);
char* strcat(char* dest, const char* source);
unsigned int strlen(const char* text);
int sceSifLoadModule(const char* path, int size, const char* args);

int func_003F5DA8(const char* path, const char* args)
{
    char name[0x100];
    if (!path) {
        D_00525F80[0] = -1;
        D_00525F80[1] = -1;
        return 0;
    }
    if (args) {
        strcpy(name, path);
        strcat(name, D_00497038);
        D_00525F80[0] = sceSifLoadModule(name, 0, 0);
        if (D_00525F80[0] >= 0) {
            strcpy(name, path);
            strcat(name, D_00497048);
            D_00525F80[1] = sceSifLoadModule(name, strlen(args) + 1, args);
            if (D_00525F80[1] < 0) {
                return -1;
            }
            return 0;
        }
    }
    return -1;
}
#endif
