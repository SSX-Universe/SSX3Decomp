#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C19A8", func_003C19A8);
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

extern tUnknownDriver D_0050AD00;
extern tUnknownSoundState sndgs;
extern void (*gMutexLockFn)(void);       // locks the sound thread's mutex
extern void (*gMutexUnlockFn)(void);       // unlocks it
extern void (*D_0050C848)(void* a, int b, int c); // the DTS encoder
extern char D_0050C910[];
extern char D_0050C800[];

int WaitSema(int semaId);
void FlushCache(int mode);
int sceSifSetDma(void* transfer, int count);
void SNDSYSI_timerservice__Fi(int ticks);
void SNDSYSI_variabletimerservice__Fv(void);
void SNDPKTPLAYI_flushcallbackdata__Fv(void);
void func_003C51E8(void* dest, void* source, int size);
void func_003C1298(void);               // frees the ended voices
void func_003C0858(char* buffer);       // saves VU0
void func_003C08F8(char* buffer);       // restores VU0
void func_003C09B8(void);               // saves the scratchpad
void func_003C0A60(void);               // restores the scratchpad
void func_003C8968(char** buffers, int frames); // mixes into the PCM buffers

// The sound thread: mixes, encodes and sends one buffer to the IOP every time its semaphore is signalled
// (SNDDRV_thread in DevvyDont's decomp; name kept func_). Never returns.
void func_003C19A8(void)
{
    unsigned int status;

    for (;;) {
        WaitSema(D_0050AD00.Semaphore);
        if (D_0050AD00.Started == 0) {
            continue;
        }
        gMutexLockFn();
        if (sndgs.PreTick != 0) {
            sndgs.PreTick();
        }
        SNDSYSI_timerservice__Fi(94);
        if (D_0050AD00.Unknown1AA8 < 0) {
            sndgs.Unknown1C0++;
        }
        SNDSYSI_variabletimerservice__Fv();
        func_003C51E8(D_0050AD00.Unknown000 + 0x800, (char*)&D_0050AD00 + 0xA40, 0x240);
        func_003C1298();
        func_003C0858(D_0050C910);
        if (D_0050AD00.ScratchpadSave != 0) {
            func_003C09B8();
        }
        func_003C8968(D_0050AD00.Buffers, D_0050AD00.Frames);
        if (sndgs.OutputMode & 2) {
            D_0050C848(D_0050AD00.Encode, D_0050AD00.EncodeArg1, D_0050AD00.EncodeArg2);
        } else if (sndgs.OutputChannels == 1) {
            func_003C51E8(D_0050AD00.Buffers[1], D_0050AD00.Buffers[0], D_0050AD00.Frames << 1);
        }
        if (D_0050AD00.ScratchpadSave != 0) {
            func_003C0A60();
        }
        func_003C08F8(D_0050C910);
        SNDPKTPLAYI_flushcallbackdata__Fv();
        *D_0050AD00.Tick1 = sndgs.ServerTick;
        *D_0050AD00.Tick2 = sndgs.ServerTick;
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
