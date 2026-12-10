#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CBC58", func_003CBC58);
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

extern tUnknownMixer D_00515B40;
extern char D_00515D80[];                 // the effect send buffer; the idle count is at 0x1800
extern char* D_00515D40;                  // the effect description
extern tUnknownNode** D_00515D44;         // its nodes
extern tUnknownNode** D_00515D48;         // the output nodes, from 1
extern int D_00515D58;                    // the channel layout
extern int D_00517600;                    // the node fed by the send
extern signed char D_0044E164[][6][6][6]; // which other outputs an output covers

void* memset(void* dest, int value, int size);
void func_003C51E8(void* dest, const void* source, int size); // copies
int SNDI_getb__FPvi(void* data, int bytes);
void func_003CF798(tUnknownNode* node, void* source);         // sets a node's source

// Runs the software effect after a mix slice (SNDMIXI_runFx in the DevvyDont decomp; name kept func_): with a send
// destination the send buffer is copied there; otherwise, until 3000 slices pass without input, the send feeds the
// effect graph and each output node is mixed into its output and the others it covers. The send buffer is cleared.
void func_003CBC58(int frames)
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
    if (D_00515B40.Unknown14 != 0) {
        func_003C51E8(D_00515B40.Unknown14, D_00515D80, frames * 4);
        memset(D_00515D80, 0, frames * 4);
        return;
    }
    buffer = D_00515D80;
    scratch = D_00515B40.UnknownB0;
    wet = D_00515B40.UnknownB4;
    if (++*(int*)(buffer + 0x1800) >= 3000) {
        return;
    }
    if (SNDI_getb__FPvi(D_00515D40 + (D_00515D58 * 4 + 4), 4) != 0) {
        func_003CF798(D_00515D44[D_00517600], buffer);
        for (i = 0; i < D_00515B40.Unknown05; i++) {
            if (done[i] != 0)
                continue;
            node = D_00515D48[i + 1];
            if (node == 0)
                continue;
            node->Process(node, frames, scratch, wet, i + 1);
            D_00515B40.Unknown1E0(frames, wet, D_00515B40.UnknownD0[i], 1.0f);
            done[i] = 1;
            table = (signed char*)D_0044E164[D_00515D58];
            route = table + D_00515B40.Unknown05 * 36 + i * 6;
            for (j = 0; j < D_00515B40.Unknown05; j++, route++) {
                if (*route >= 0) {
                    D_00515B40.Unknown1E0(frames, wet, D_00515B40.UnknownD0[*route], 1.0f);
                    done[*route] = 1;
                }
            }
        }
    }
    memset(D_00515D80, 0, frames * 4);
}
#endif
