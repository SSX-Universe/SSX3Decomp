#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CBC58", SNDMIXI_runfx);
#ifdef SKIP_ASM
// A filter chain node: its process function comes first.
typedef struct tUnknownNode {
    int (*Process)(struct tUnknownNode* self, int frames, void* source, void* dest, int requester);
} tUnknownNode;

typedef struct {
    char Unknown00[5];
    unsigned char Unknown05; // the number of outputs
    char Unknown06[0x14 - 6];
    void* Unknown14;         // where the send goes instead, when set
    char Unknown18[0xB0 - 0x18];
    void* UnknownB0;
    void* UnknownB4;
    char UnknownB8[0xD0 - 0xB8];
    void* UnknownD0[6];      // the mix buffers
    char UnknownE8[0x1E0 - 0xE8];
    void (*Unknown1E0)(int frames, void* source, void* dest, float gain);
} tUnknownMixer;

extern tUnknownMixer sndmix;
extern char sndfxsend[];                 // the effect send buffer; the idle count is at 0x1800
extern char* sndfxdesc;                  // the effect description
extern tUnknownNode** sndfxnodes;         // its nodes
extern tUnknownNode** sndfxoutputs;         // the output nodes, from 1
extern int sndfxlayout;                    // the channel layout
extern int sndfxnumrecords;                    // the node fed by the send
extern signed char sndoutputcover[][6][6][6]; // which other outputs an output covers

void* memset(void* dest, int value, int size);
void func_003C51E8(void* dest, const void* source, int size); // copies
int SNDI_getb__FPvi(void* data, int bytes);
void SFILTER_sourceinit(tUnknownNode* node, void* source);         // sets a node's source

// Runs the software effect after a mix slice (SNDMIXI_runFx in the DevvyDont decomp; name kept func_): with a send
// destination the send buffer is copied there; otherwise, until 3000 slices pass without input, the send feeds the
// effect graph and each output node is mixed into its output and the others it covers. The send buffer is cleared.
void SNDMIXI_runfx(int frames)
{
    int done[6];
    void* scratch;
    void* wet;
    int i, j;
    tUnknownNode* node;
    signed char* route;
    signed char* table;
    char* buffer;

    memset(done, 0, 0x18);
    if (sndmix.Unknown14 != 0) {
        func_003C51E8(sndmix.Unknown14, sndfxsend, frames * 4);
        memset(sndfxsend, 0, frames * 4);
        return;
    }
    buffer = sndfxsend;
    scratch = sndmix.UnknownB0;
    wet = sndmix.UnknownB4;
    if (++*(int*)(buffer + 0x1800) >= 3000) {
        return;
    }
    if (SNDI_getb__FPvi(sndfxdesc + (sndfxlayout * 4 + 4), 4) != 0) {
        SFILTER_sourceinit(sndfxnodes[sndfxnumrecords], buffer);
        for (i = 0; i < sndmix.Unknown05; i++) {
            if (done[i] != 0)
                continue;
            node = sndfxoutputs[i + 1];
            if (node == 0)
                continue;
            node->Process(node, frames, scratch, wet, i + 1);
            sndmix.Unknown1E0(frames, wet, sndmix.UnknownD0[i], 1.0f);
            done[i] = 1;
            table = (signed char*)sndoutputcover[sndfxlayout];
            route = table + sndmix.Unknown05 * 36 + i * 6;
            for (j = 0; j < sndmix.Unknown05; j++, route++) {
                if (*route >= 0) {
                    sndmix.Unknown1E0(frames, wet, sndmix.UnknownD0[*route], 1.0f);
                    done[*route] = 1;
                }
            }
        }
    }
    memset(sndfxsend, 0, frames * 4);
}
#endif
