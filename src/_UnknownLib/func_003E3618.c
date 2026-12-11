#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E3618", CDVD_readsector);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00[2];
    int mediaMode; // 0x08
} tUnknownCdSettings;

extern tUnknownCdSettings cdoptions;
extern int gDiscState[]; // the disc state (the sector to read is the word at 0x2C)
extern char cdsectorbuffer[]; // the sector buffer

int sceCdInit(int mode);
int sceCdMmode(int media);
int sceCdDiskReady(int mode);
int sceCdRead(int lsn, int sectors, void* buf, int* mode);
int sceCdSync(int mode);
int sceCdGetError(void);
void CDVD_sleep(int time);

// Reads the disc sector in the state's sector word into the sector buffer and returns the buffer. Retries until the
// read reports no error, sleeping between polls; after ten failures the CD library is initialised again.
char* CDVD_readsector(void)
{
    int tries = 10;
    int busy;
    int ok;
    do {
        if (tries == 0) {
            sceCdInit(0);
            tries = 10;
            sceCdMmode(cdoptions.mediaMode);
        }
        sceCdDiskReady(0);
        while (sceCdRead(gDiscState[11], 1, cdsectorbuffer, &gDiscState[7]) == 0) {
            CDVD_sleep(0x1E0);
        }
        do {
            busy = sceCdSync(1);
            CDVD_sleep(0x1E0);
        } while (busy != 0);
        ok = sceCdGetError() == 0;
        if (!ok) {
            tries--;
        }
    } while (!ok);
    return cdsectorbuffer;
}
#endif
