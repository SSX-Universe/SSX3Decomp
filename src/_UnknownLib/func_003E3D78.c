#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E3D78", func_003E3D78);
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

extern tUnknown00519C40 D_00519C40;
extern tUnknown00450C58 D_00450C58;
extern char D_0051A480[]; // the callback thread's stack

void MEM_copy(void* dest, void* source, int size);
void func_003E35B0(int hsyncs); // sleeps
void func_003E3AD8(int reason); // the read callback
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
int func_003E3D78(void)
{
    tUnknownCdRequest req;
    int tries;
    int busy;

    tries = 0;
    sceCdCallback(0);
    MEM_copy(&req, &D_00519C40.Unknown20, 0x18);
    do {
        tries++;
        while (sceCdInit(0) == 0) {
            func_003E35B0(7200);
            while (sceCdInit(5) == 0) {
                func_003E35B0(7200);
            }
        }
        sceCdMmode(D_00450C58.Unknown8);
        func_003E35B0((unsigned short)(tries * 0x1E0));
        while (sceCdRead(0x10, 1, D_00519C40.Unknown3C, D_00519C40.Unknown1C) == 0) {
            func_003E35B0((unsigned short)(tries * 0x1E0));
        }
        do {
            busy = sceCdSync(1);
            func_003E35B0((unsigned short)(tries * 0x1E0));
        } while (busy != 0);
        if (sceCdGetError() == 0 && req.Unknown10 > 0) {
            do {
                sceCdDiskReady(0);
                while (sceCdRead(req.Unknown0C, 1, (D_00519C40.Unknown00 & 1) ? D_00519C40.Unknown3C : req.Unknown14, D_00519C40.Unknown1C) == 0) {
                    func_003E35B0((unsigned short)(tries * 0x1E0));
                }
                do {
                    busy = sceCdSync(1);
                    func_003E35B0((unsigned short)(tries * 0x1E0));
                } while (busy != 0);
                if (sceCdGetError() != 0) {
                    func_003E35B0(7200);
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
    sceCdCallback(func_003E3AD8);
    SignalSema(D_00519C40.Unknown0C);
    return 0;
}
#endif
