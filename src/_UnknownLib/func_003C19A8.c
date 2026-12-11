#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C19A8", SNDDRV_thread);
#ifdef SKIP_ASM
// The sound driver's state (only what the sound thread uses is named).
typedef struct {
    char Unknown000[0x800];
    char Reply[0x240];                 // the IOP's reply is copied from here to Unknown0A40
    char Unknown_A40[0xCB4 - 0xA40];
    int* Tick1;
    int* Tick2;
    char Unknown_CBC[0x1AA4 - 0xCBC];
    int Semaphore;
    int Unknown1AA8;                   // negative when there is no VBlank handler
    char Unknown1AAC;
    signed char Started;
    unsigned short ScratchpadSave;
    short Frames;
    char Unknown1AB2[0xA];
    char* Buffers[2];
    char Unknown1AC4[0x18];
    char Encode[0x18];
    int EncodeArg1;
    char Unknown1AF8[4];
    int EncodeArg2;
} tUnknownDriver;

// The sound state (only what the sound thread uses is named).
typedef struct {
    char Unknown000[0x47];
    unsigned char OutputChannels;
    char Unknown048;
    unsigned char OutputMode;
    char Unknown04A[0x1C0 - 0x4A];
    int Unknown1C0; // bumped when there is no VBlank handler
    char Unknown1C4[0x328 - 0x1C4];
    void (*PreTick)(void);
    void (*PostTick)(void);
    volatile unsigned int ServerTick;
} tUnknownSoundState;

extern tUnknownDriver SndDrvPs2;
extern tUnknownSoundState sndgs;
extern void (*gMutexLockFn)(void);       // locks the sound thread's mutex
extern void (*gMutexUnlockFn)(void);       // unlocks it
extern void (*snddtsencode)(void* a, int b, int c); // the DTS encoder
extern char snddrvthreadstate[];
extern char D_0050C800[];

int WaitSema(int semaId);
void FlushCache(int mode);
int sceSifSetDma(void* transfer, int count);
void SNDSYSI_timerservice__Fi(int ticks);
void SNDSYSI_variabletimerservice__Fv(void);
void SNDPKTPLAYI_flushcallbackdata__Fv(void);
void func_003C51E8(void* dest, void* source, int size);
void SNDDRV_freeendedvoices(void);               // frees the ended voices
void SNDDRV_vu0save(char* buffer);       // saves VU0
void SNDDRV_vu0restore(char* buffer);       // restores VU0
void SNDDRV_sprsave(void);               // saves the scratchpad
void SNDDRV_sprrestore(void);               // restores the scratchpad
void MIX_audio(char** buffers, int frames); // mixes into the PCM buffers

// The sound thread: mixes, encodes and sends one buffer to the IOP every time its semaphore is signalled
// (SNDDRV_thread in DevvyDont's decomp; name kept func_). Never returns.
void SNDDRV_thread(void)
{
    unsigned int status;

    for (;;) {
        WaitSema(SndDrvPs2.Semaphore);
        if (SndDrvPs2.Started == 0) {
            continue;
        }
        gMutexLockFn();
        if (sndgs.PreTick != 0) {
            sndgs.PreTick();
        }
        SNDSYSI_timerservice__Fi(94);
        if (SndDrvPs2.Unknown1AA8 < 0) {
            sndgs.Unknown1C0++;
        }
        SNDSYSI_variabletimerservice__Fv();
        func_003C51E8(SndDrvPs2.Unknown000 + 0x800, (char*)&SndDrvPs2 + 0xA40, 0x240);
        SNDDRV_freeendedvoices();
        SNDDRV_vu0save(snddrvthreadstate);
        if (SndDrvPs2.ScratchpadSave != 0) {
            SNDDRV_sprsave();
        }
        MIX_audio(SndDrvPs2.Buffers, SndDrvPs2.Frames);
        if (sndgs.OutputMode & 2) {
            snddtsencode(SndDrvPs2.Encode, SndDrvPs2.EncodeArg1, SndDrvPs2.EncodeArg2);
        } else if (sndgs.OutputChannels == 1) {
            func_003C51E8(SndDrvPs2.Buffers[1], SndDrvPs2.Buffers[0], SndDrvPs2.Frames << 1);
        }
        if (SndDrvPs2.ScratchpadSave != 0) {
            SNDDRV_sprrestore();
        }
        SNDDRV_vu0restore(snddrvthreadstate);
        SNDPKTPLAYI_flushcallbackdata__Fv();
        *SndDrvPs2.Tick1 = sndgs.ServerTick;
        *SndDrvPs2.Tick2 = sndgs.ServerTick;
        FlushCache(0);
        do {
            __asm__ volatile("di");
            __asm__ volatile("sync.p");
            __asm__ volatile("mfc0 %0, $12" : "=r"(status));
        } while (status & 0x10000);
        sceSifSetDma(D_0050C800, 1);
        __asm__ volatile("ei");
        if (sndgs.PostTick != 0) {
            sndgs.PostTick();
        }
        gMutexUnlockFn();
    }
}
#endif
