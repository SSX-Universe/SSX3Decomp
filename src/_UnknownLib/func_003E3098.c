#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E3098", FILEDEV_resolvename);
#ifdef SKIP_ASM
extern char* hostdevice[];        // the host device root ("host0:")
extern char currentdirectory[0x100]; // the current directory
extern char* CDdevicename[];     // "cd:"
extern int currentfilesystem[];

char* strchr(char* string, int c);
int strlen(char* string);
int strncmp(char* a, char* b, int n);
char* strcat(char* dest, char* source);

// Turns a file name into a device path and says which device it is on, 1 disc or 2 host (FILEDEV_resolvename in
// DevvyDont's decomp; name kept func_). The default device is the current file system. A name with a ':' must start
// with the disc prefix (dropped) or the host root (dropped); any other prefix is refused (empty out) on a disc
// default, or unless its third character is the ':'. Host paths get the host root back in front, a name not starting
// with a slash or '~' gets the current directory in front, and backslashes become slashes. A refused name returns
// before kind is written.
void FILEDEV_resolvename(char* path, char* out, int* kind)
{
    int k;
    out[0] = 0;
    k = currentfilesystem[0];
    if (strchr(path, 58) != 0) {
        int n = strlen(hostdevice[0]);
        if (strncmp(path, CDdevicename[0], 3) == 0) {
            k = 1;
            path += 3;
        } else if (strncmp(path, hostdevice[0], n) == 0) {
            path += n;
            k = 2;
        } else {
            if (currentfilesystem[0] == 1)
                return;
            if (path[2] != 58)
                return;
        }
    }
    if (k == 2) {
        strcat(out, hostdevice[0]);
    }
    if (path[0] != 92 && path[0] != 47 && path[0] != 0x7E) {
        strcat(out, currentdirectory);
    }
    strcat(out, path);
    for (; *out != 0; out++) {
        if (*out == 92) {
            *out = 47;
        }
    }
    if (kind != 0) {
        *kind = k;
    }
}
#endif
