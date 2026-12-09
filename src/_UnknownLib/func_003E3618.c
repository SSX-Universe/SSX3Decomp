#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E3618", func_003E3618);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00[2];
    int mediaMode; // 0x08
} tUnknownCdSettings;

extern tUnknownCdSettings D_00450C58;
extern int D_00519C40[]; // the disc state (the sector to read is the word at 0x2C)
extern char D_00519C80[]; // the sector buffer

int sceCdInit(int mode);
int sceCdMmode(int media);
int sceCdDiskReady(int mode);
int sceCdRead(int lsn, int sectors, void* buf, int* mode);
int sceCdSync(int mode);
int sceCdGetError(void);
void func_003E35B0(int time);

// Reads the disc sector in the state's sector word into the sector buffer and returns the buffer. Retries until the
// read reports no error, sleeping between polls; after ten failures the CD library is initialised again.
char* func_003E3618(void)
{
    int tries = 10;
    int busy;
    int ok;
    do {
        if (tries == 0) {
            sceCdInit(0);
            tries = 10;
            sceCdMmode(D_00450C58.mediaMode);
        }
        sceCdDiskReady(0);
        while (sceCdRead(D_00519C40[11], 1, D_00519C80, &D_00519C40[7]) == 0) {
            func_003E35B0(0x1E0);
        }
        do {
            busy = sceCdSync(1);
            func_003E35B0(0x1E0);
        } while (busy != 0);
        ok = sceCdGetError() == 0;
        if (!ok) {
            tries--;
        }
    } while (!ok);
    return D_00519C80;
}
#endif
