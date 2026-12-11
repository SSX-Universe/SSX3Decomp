#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CB1A8", SFILTER_timestretch);
#ifdef SKIP_ASM
// A filter node: its process function is at +0x0 (no source names; only what this function uses is declared).
typedef struct tFilterNode {
    int (*Process)(struct tFilterNode* node, int frames, int* dst, int src, int requester);
} tFilterNode;

// The time-stretch filter's state.
typedef struct {
    char Unknown00[8];
    tFilterNode* Next; // the node feeding it
    char Unknown0C[0xE];
    unsigned char Requester;
    char Unknown1B[5];
    int PacketHandle; // negative when the voice isn't packet-fed
} tTimeStretch;

int stretchframesneeded(tTimeStretch* self, int wanted);
int stretch(tTimeStretch* self, int n, int src, int* buf);
int SNDPKTPLAY_framesoutstanding(int chan);
void* memset(void* dst, int value, unsigned int size);

// Time-stretches a voice's audio (SFILTER_timestretch in DevvyDont's decomp; name kept func_): works out the input it
// needs (stretchframesneeded), waits (returns 0) until the packet player holds that many frames for a packet-fed voice, pulls the
// input from the feeding node (passing on a result of 0 or less), stretches it (stretch) and zero-fills any shortfall.
// Returns n.
int SFILTER_timestretch(tTimeStretch* self, int n, int srcBuffer, int* buf)
{
    int avail = stretchframesneeded(self, n);
    int framesDone;

    if (self->PacketHandle >= 0) {
        if (SNDPKTPLAY_framesoutstanding(self->PacketHandle) < avail) {
            return 0;
        }
    }
    if (avail > 0) {
        framesDone = self->Next->Process(self->Next, avail, buf, srcBuffer, self->Requester);
        if (framesDone <= 0) {
            return framesDone;
        }
    }
    framesDone = stretch(self, n, srcBuffer, buf);
    if (framesDone < n) {
        int* tail = buf + framesDone;
        memset(tail, 0, (n - framesDone) * 4);
    }
    return n;
}
#endif
