#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C2268", SNDPLATFORM_restore__Fv);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown000[0x176];
    volatile unsigned char Unknown176; // the critical section depth
    char Unknown177[9];
    volatile unsigned int Unknown180;  // the service tick count
} tUnknown0050A8E8;

typedef struct {
    int Unknown0; // IOP memory
    char Unknown4[0xC];
} tUnknownIopBuffer;

typedef struct {
    char Unknown0000[0xE8C];
    tUnknownIopBuffer UnknownE8C[1];
    char UnknownE9C[0x1AA0 - 0xE9C];
    void* Unknown1AA0;
    int Unknown1AA4; // the semaphore
    int Unknown1AA8; // the interrupt handler, negative for none
    char Unknown1AAC;
    char Unknown1AAD;
    char Unknown1AAE[0x1AD4 - 0x1AAE];
    void* Unknown1AD4;
    int Unknown1AD8;
    char Unknown1ADC[0x1AF8 - 0x1ADC];
    void* Unknown1AF8;
    char Unknown1AFC[0x1B38 - 0x1AFC];
    void* Unknown1B38;
} tUnknown0050AD00;

typedef struct {
    int status;
    char Unknown04[0x2C];
} tUnknownThreadStatus;

extern tUnknown0050A8E8 D_0050A8E8;
extern tUnknown0050AD00 D_0050AD00;
extern int D_00512B20[]; // the sound thread

void SNDSYS_entercritical(void);
void SNDSYS_leavecritical(void);
void SNDSYS_service(void);
void DisableIntc(int cause);
int RemoveIntcHandler(int cause, int handler);
void EnableIntc(int cause);
void func_003C0B10(int a, int b, int c);
void ReferThreadStatus(int thread, tUnknownThreadStatus* status);
void DeleteThread(int thread);
void TerminateThread(int thread);
void DeleteSema(int sema);
void sceSifFreeIopHeap(int address);
void func_003CBC00(int value);
void SNDMEMI_free__FPv(void* memory);
void func_003C8018(void);

int SNDPLATFORM_restore__Fv(void)
{
    tUnknownThreadStatus status;
    unsigned int end;
    int i;

    while (D_0050A8E8.Unknown176) {
        SNDSYS_leavecritical();
    }
    end = D_0050A8E8.Unknown180 + 10;
    while (D_0050A8E8.Unknown180 < end) {
        SNDSYS_service();
    }
    if (D_0050AD00.Unknown1AA8 >= 0) {
        DisableIntc(2);
        if (RemoveIntcHandler(2, D_0050AD00.Unknown1AA8) > 0) {
            EnableIntc(2);
        }
    }
    func_003C0B10(1, 0, 0);
    ReferThreadStatus(D_00512B20[0], &status);
    if (status.status == 0x10) {
        DeleteThread(D_00512B20[0]);
    } else {
        TerminateThread(D_00512B20[0]);
        DeleteThread(D_00512B20[0]);
    }
    DeleteSema(D_0050AD00.Unknown1AA4);
    for (i = 0; i < 1; i++) {
        sceSifFreeIopHeap(D_0050AD00.UnknownE8C[i].Unknown0);
    }
    func_003CBC00(0);
    D_0050AD00.Unknown1AAD = 0;
    SNDSYS_entercritical();
    if (D_0050AD00.Unknown1AD4) {
        SNDMEMI_free__FPv(D_0050AD00.Unknown1AD4);
        D_0050AD00.Unknown1AD4 = 0;
        D_0050AD00.Unknown1AD8 = 0;
    }
    if (D_0050AD00.Unknown1AF8) {
        SNDMEMI_free__FPv(D_0050AD00.Unknown1AF8);
        D_0050AD00.Unknown1AF8 = 0;
    }
    if (D_0050AD00.Unknown1B38) {
        SNDMEMI_free__FPv(D_0050AD00.Unknown1B38);
        D_0050AD00.Unknown1B38 = 0;
    }
    func_003C8018();
    SNDMEMI_free__FPv(D_0050AD00.Unknown1AA0);
    SNDSYS_leavecritical();
    return 0;
}
#endif
