#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E3B00", func_003E3B00);
#ifdef SKIP_ASM
extern int D_00519C40[]; // the disc state (flags first; no source names)

int sceCdRead(int lsn, int sectors, int buf, int* mode);
int sceCdSync(int mode);
void func_003E35B0(unsigned short time);

// Issues the CD read of the current step (CDVD_issueStepRead in DevvyDont's decomp; name kept func_): the sectors at
// +0x30 from sector +0x2C go into the sector buffer (+0x3C) when flag bit 0 is set, else straight into the destination
// (+0x34). Up to three tries, sleeping and syncing between them; sets flag 2 (reading) on success, flags 2 and 4 (failed,
// for the recovery in func_003E4000) otherwise.
void func_003E3B00(void)
{
    int* readState = &D_00519C40[8];
    int* cdState = D_00519C40;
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
        if (sceCdRead(readState[3], readState[4], readBuf, &D_00519C40[7]) != 0) {
            D_00519C40[0] |= 2;
            ok = 1;
            break;
        }
        func_003E35B0(i + 1);
        sceCdSync(0);
    }
    if (!ok) {
        D_00519C40[0] |= 6;
    }
}
#endif
