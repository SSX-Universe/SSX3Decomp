#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CC630", func_003CC630);
#ifdef SKIP_ASM
// The software effect's header (0x38 bytes).
typedef struct {
    char Unknown00[8];
    int Counts[12]; // the node and link counts, by channel layout
} tUnknownFxHeader;

// The mixer state.
typedef struct {
    char Unknown00[5];
    unsigned char Channels;
    char Unknown06[0xF - 0x6];
    signed char Send;
    void* Output;
} tUnknownMixer;

extern tUnknownFxHeader D_005175C0;
extern int D_005175C8[];
extern int D_0044E870[];  // each node type's size
extern int D_0044E898;
extern int D_00515D54;
extern int D_00515D58;
extern unsigned char* D_005175F8;
extern unsigned char* D_005175FC;
extern tUnknownMixer D_00515B40;

void func_003CC848(void);                  // stops the current effect
void func_003C51E8(void* dest, void* source, int size);
int SNDI_getb__FPvi(void* data, int size);
void func_003CC070(int outputRate, unsigned char* data); // builds the effect graph
void func_003CBC58(void);                  // runs the effect

// Loads a software effect (reverb) and starts it (MIX_startSoftwareFx in DevvyDont's decomp; name kept func_):
// removes the current one, copies the 0x38-byte header, picks the largest channel layout the effect has nodes for up
// to the mixer's output count, finds that layout's node and link lists, builds the graph and installs the effect as
// the mixer's output hook.
void func_003CC630(int outputRate, unsigned char* data)
{
    unsigned char* nodeCursor = data + 0x38;
    int n;
    int i;
    int j;
    int k;

    func_003CC848();
    D_0044E898 = 1;
    func_003C51E8(&D_005175C0, data, 0x38);
    n = D_00515B40.Channels - 1;
    if (SNDI_getb__FPvi(&D_005175C0.Counts[n], 4) != 0) {
        D_00515D58 = D_00515B40.Channels;
    } else {
        while (SNDI_getb__FPvi(&D_005175C8[n], 4) == 0) {
            n--;
        }
        D_00515D58 = n + 1;
    }
    D_00515D54 = D_00515D58;
    for (i = 0; i < n; i++) {
        k = SNDI_getb__FPvi(&D_005175C8[i], 4);
        for (j = 0; j < k; j++) {
            nodeCursor += D_0044E870[*nodeCursor];
        }
        nodeCursor += SNDI_getb__FPvi(&D_005175C8[i + 6], 4) * 12;
    }
    D_005175F8 = nodeCursor;
    k = SNDI_getb__FPvi(&D_005175C8[n], 4);
    for (j = 0; j < k; j++) {
        nodeCursor += D_0044E870[*nodeCursor];
    }
    D_005175FC = nodeCursor;
    func_003CC070(outputRate, data);
    D_00515B40.Output = func_003CBC58;
    D_00515B40.Send = 1;
}
#endif
