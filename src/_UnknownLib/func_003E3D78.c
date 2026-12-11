#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E3D78", CDVD_recoverread);
#ifdef SKIP_ASM
// A read in progress.
typedef struct {
    int Unknown00;  // the bytes left
    int Unknown04;
    int Unknown08;
    int Unknown0C;  // the sector
    int Unknown10;  // the sectors left
    char* Unknown14; // the destination
} tUnknownCdRequest;

typedef struct {
    int Unknown00;  // flags
    int Unknown04;
    int Unknown08;
    int Unknown0C;  // the semaphore
    char Unknown10[0x1C - 0x10];
    char Unknown1C[4]; // the read mode
    tUnknownCdRequest Unknown20;
    int Unknown38;
    char* Unknown3C; // a sector buffer
} tUnknown00519C40;

typedef struct {
    int Unknown0;
    int Unknown4;
    int Unknown8; // the media mode
    int UnknownC;
} tUnknown00450C58;

extern tUnknown00519C40 gDiscState;
extern tUnknown00450C58 cdoptions;
extern char D_0051A480[]; // the callback thread's stack

void MEM_copy(void* dest, void* source, int size);
void CDVD_sleep(int hsyncs); // sleeps
void CDVD_readcallback(int reason); // the read callback
int sceCdCallback(void* function);
void sceCdInitEeCB(int priority, void* stack, int size);
int sceCdSync(int mode);
int sceCdInit(int mode);
void sceCdDiskReady(int mode);
int sceCdRead(int sector, int count, void* dest, void* mode);
int sceCdGetError(void);
void sceCdMmode(int mode);
void SignalSema(int sema);

// Recovers a failed disc read synchronously and restarts the callback thread (CDVD_recoverRead in the DevvyDont decomp;
// name kept func_).
int CDVD_recoverread(void)
{
    tUnknownCdRequest req;
    int tries;
    int busy;

    tries = 0;
    sceCdCallback(0);
    MEM_copy(&req, &gDiscState.Unknown20, 0x18);
    do {
        tries++;
        while (sceCdInit(0) == 0) {
            CDVD_sleep(7200);
            while (sceCdInit(5) == 0) {
                CDVD_sleep(7200);
            }
        }
        sceCdMmode(cdoptions.Unknown8);
        CDVD_sleep((unsigned short)(tries * 0x1E0));
        while (sceCdRead(0x10, 1, gDiscState.Unknown3C, gDiscState.Unknown1C) == 0) {
            CDVD_sleep((unsigned short)(tries * 0x1E0));
        }
        do {
            busy = sceCdSync(1);
            CDVD_sleep((unsigned short)(tries * 0x1E0));
        } while (busy != 0);
        if (sceCdGetError() == 0 && req.Unknown10 > 0) {
            do {
                sceCdDiskReady(0);
                while (sceCdRead(req.Unknown0C, 1, (gDiscState.Unknown00 & 1) ? gDiscState.Unknown3C : req.Unknown14, gDiscState.Unknown1C) == 0) {
                    CDVD_sleep((unsigned short)(tries * 0x1E0));
                }
                do {
                    busy = sceCdSync(1);
                    CDVD_sleep((unsigned short)(tries * 0x1E0));
                } while (busy != 0);
                if (sceCdGetError() != 0) {
                    CDVD_sleep(7200);
                    break;
                }
                req.Unknown0C++;
                req.Unknown10--;
                req.Unknown14 += 0x800;
                req.Unknown00 -= 0x800;
            } while (req.Unknown10 > 0);
        }
    } while (sceCdGetError() != 0);
    sceCdInitEeCB(11, D_0051A480, 0x800);
    sceCdCallback(CDVD_readcallback);
    SignalSema(gDiscState.Unknown0C);
    return 0;
}
#endif
