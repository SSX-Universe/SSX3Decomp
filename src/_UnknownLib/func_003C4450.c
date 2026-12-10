#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4450", func_003C4450);
#ifdef SKIP_ASM
// A queued sound-memory transfer (0x10 bytes).
typedef struct {
    unsigned int Key;      // the id, 0 for a free slot
    int Unknown04;
    int Unknown08;
    unsigned short Unknown0C;
    unsigned char Priority;
    char Unknown0F;
} tUnknownTransfer;

typedef struct {
    int Unknown00;
    int Staging; // the IOP staging address
} tUnknownPort;

// The sound driver's state (only the transfer queue and the staging ports are named).
typedef struct {
    char Unknown000[0xCC0];
    volatile unsigned char Count; // the number of queued transfers (volatile: the retail load is not folded into a signed lb)
    volatile unsigned char Chosen; // the entry picked (volatile like Count)
    unsigned char Running;
    char Unknown0CC3;
    unsigned int StartTick;
    tUnknownTransfer Queue[28];
    char Unknown0E88[4];
    int Staging;
} tUnknownDriver;

// The 0x30-byte request sent to the IOP.
typedef struct {
    char Command;
    char Unknown01[0xF];
    int Unknown10;
    int Key;
    int Staging;
    int Size;
    unsigned short Length;
    unsigned short Priority;
    char Unknown24[0xC];
} tUnknownRequest;

typedef struct {
    char Unknown000[0x180];
    unsigned int audiotick;
} tUnknownSoundState;

extern tUnknownSoundState sndgs;
extern tUnknownDriver D_0050AD00;
extern tUnknownRequest D_00515780;
void func_003C43C0(int source, int staging, int length, int inInterrupt); // copies the data to the IOP
void sceSifSendCmd(int command, void* packet, int size, int a, int b, int c);
void isceSifSendCmd(int command, void* packet, int size, int a, int b, int c);

// Starts the next queued sound-memory transfer (SNDDRV_startNextTransfer in DevvyDont's decomp; name kept func_):
// picks the queued entry with the highest priority, the lowest id among equals, hands its data to the IOP and sends
// the IOP a request for it (from an interrupt through the i-variant of the send).
void func_003C4450(int inInterrupt)
{
    int count = 0;
    unsigned int best = 0xFFFFFFFF;
    unsigned char priority = 0;
    int i;
    tUnknownTransfer* chosen;
    for (i = 0; i < 28; i++) {
        tUnknownTransfer* entry = &D_0050AD00.Queue[i];
        if (entry->Key != 0) {
            count++;
            if (priority < entry->Priority) {
                D_0050AD00.Chosen = i;
                best = entry->Key;
                priority = entry->Priority;
            } else if (entry->Priority == priority && entry->Key < best) {
                D_0050AD00.Chosen = i;
                best = entry->Key;
            }
            if (count >= (signed char)D_0050AD00.Count) {
                break;
            }
        }
    }
    chosen = &D_0050AD00.Queue[(signed char)D_0050AD00.Chosen];
    D_0050AD00.StartTick = sndgs.audiotick;
    func_003C43C0(chosen->Unknown04, D_0050AD00.Staging, chosen->Unknown0C, inInterrupt);
    D_0050AD00.Running = 1;
    D_00515780.Command = 0x30;
    D_00515780.Unknown10 = 1;
    D_00515780.Key = chosen->Key;
    D_00515780.Staging = D_0050AD00.Staging;
    D_00515780.Size = chosen->Unknown08;
    D_00515780.Length = chosen->Unknown0C;
    D_00515780.Priority = chosen->Priority;
    if (inInterrupt != 0) {
        isceSifSendCmd(0, &D_00515780, 0x30, 0, 0, 0);
        return;
    }
    sceSifSendCmd(0, &D_00515780, 0x30, 0, 0, 0);
}
#endif
