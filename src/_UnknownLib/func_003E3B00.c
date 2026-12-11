#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E3B00", CDVD_issueread);
#ifdef SKIP_ASM
extern int gDiscState[]; // the disc state (flags first; no source names)

int sceCdRead(int lsn, int sectors, int buf, int* mode);
int sceCdSync(int mode);
void CDVD_sleep(unsigned short time);

// Issues the CD read of the current step (CDVD_issueStepRead in DevvyDont's decomp; name kept func_): the sectors at
// +0x30 from sector +0x2C go into the sector buffer (+0x3C) when flag bit 0 is set, else straight into the destination
// (+0x34). Up to three tries, sleeping and syncing between them; sets flag 2 (reading) on success, flags 2 and 4 (failed,
// for the recovery in CDVD_checkread) otherwise.
void CDVD_issueread(void)
{
    int* readState = &gDiscState[8];
    int* cdState = gDiscState;
    int readBuf;
    int ok;
    int i;

    if (cdState[0] & 1) {
        readBuf = cdState[15];
    } else {
        readBuf = readState[5];
    }
    ok = 0;
    for (i = 0; i < 3; i++) {
        if (sceCdRead(readState[3], readState[4], readBuf, &gDiscState[7]) != 0) {
            gDiscState[0] |= 2;
            ok = 1;
            break;
        }
        CDVD_sleep(i + 1);
        sceCdSync(0);
    }
    if (!ok) {
        gDiscState[0] |= 6;
    }
}
#endif
