#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CC630", MIX_startsoftwarefx);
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

extern tUnknownFxHeader sndfxheader;
extern int sndfxheaderdata[];
extern int sndfxrecordsize[];  // each node type's size
extern int sndfxinited;
extern int sndfxcount;
extern int sndfxlayout;
extern unsigned char* sndfxbufa;
extern unsigned char* sndfxbufb;
extern tUnknownMixer sndmix;

void MIX_stopsoftwarefx(void);                  // stops the current effect
void func_003C51E8(void* dest, void* source, int size);
int SNDI_getb__FPvi(void* data, int size);
void SNDMIXI_buildfx(int outputRate, unsigned char* data); // builds the effect graph
void SNDMIXI_runfx(void);                  // runs the effect

// Loads a software effect (reverb) and starts it (MIX_startSoftwareFx in DevvyDont's decomp; name kept func_):
// removes the current one, copies the 0x38-byte header, picks the largest channel layout the effect has nodes for up
// to the mixer's output count, finds that layout's node and link lists, builds the graph and installs the effect as
// the mixer's output hook.
void MIX_startsoftwarefx(int outputRate, unsigned char* data)
{
    unsigned char* nodeCursor = data + 0x38;
    int n;
    int i;
    int j;
    int k;

    MIX_stopsoftwarefx();
    sndfxinited = 1;
    func_003C51E8(&sndfxheader, data, 0x38);
    n = sndmix.Channels - 1;
    if (SNDI_getb__FPvi(&sndfxheader.Counts[n], 4) != 0) {
        sndfxlayout = sndmix.Channels;
    } else {
        while (SNDI_getb__FPvi(&sndfxheaderdata[n], 4) == 0) {
            n--;
        }
        sndfxlayout = n + 1;
    }
    sndfxcount = sndfxlayout;
    for (i = 0; i < n; i++) {
        k = SNDI_getb__FPvi(&sndfxheaderdata[i], 4);
        for (j = 0; j < k; j++) {
            nodeCursor += sndfxrecordsize[*nodeCursor];
        }
        nodeCursor += SNDI_getb__FPvi(&sndfxheaderdata[i + 6], 4) * 12;
    }
    sndfxbufa = nodeCursor;
    k = SNDI_getb__FPvi(&sndfxheaderdata[n], 4);
    for (j = 0; j < k; j++) {
        nodeCursor += sndfxrecordsize[*nodeCursor];
    }
    sndfxbufb = nodeCursor;
    SNDMIXI_buildfx(outputRate, data);
    sndmix.Output = SNDMIXI_runfx;
    sndmix.Send = 1;
}
#endif
