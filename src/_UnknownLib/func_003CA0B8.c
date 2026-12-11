#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA0B8", SFILTER_unpackxalf);
#ifdef SKIP_ASM
// The EA-XA decoder's two history samples.
typedef struct {
    float Unknown0;
    float Unknown4;
} tUnknownHistory;

// A looped EA-XA decoder node.
typedef struct {
    char Unknown00[0x1C];
    void* Unknown1C;  // the decoder
    int Unknown20;    // the current frame
    int Unknown24;    // the loop start
    int Unknown28;    // the loop end
    int Unknown2C;    // the loop data
    int Unknown30;    // the codec version
    int Unknown34;    // the sample data
    int Unknown38;    // the total frames
    int Unknown3C;    // the history at the sustain start is saved
    int Unknown40;    // the data before the sustain start has been fed
    int Unknown44;    // the sustain start
    int Unknown48;    // the sustain end
    float Unknown4C;  // the saved history
    float Unknown50;
} tUnknownXaLoop;

int Feed__Q23Snd12CEAXABLKDecfPvii(void* decoder, int data, int bytes, int frames); // feeds data
int Decode__Q23Snd12CEAXABLKDecfPPfi(void* decoder, float** pout, int n);             // decodes frames
tUnknownHistory GetState__Q23Snd12CEAXABLKDecf(void* decoder);
void SetState__Q23Snd12CEAXABLKDecfPQ23Snd8XAFSTATE(void* decoder, const tUnknownHistory* history);

// Decodes frames of a looped EA-XA ADPCM sample (SFILTER_unpackxalf in the DevvyDont decomp; name kept func_): codec
// versions below 3 refeed 28-frame blocks around the sustain loop, restoring the decoder history; later versions refeed
// the loop data.
int SFILTER_unpackxalf(tUnknownXaLoop* node, int n, void* source, float* buf)
{
    int used = 0;
    int got;
    float* dst = buf;
    tUnknownHistory history;
    struct {
        int Unknown0[2];
        float Unknown8[30];
    } scratch;
    float* scratchCursor;

    if (node->Unknown30 < 3) {
        int k;
        if (node->Unknown40 == 0) {
            k = node->Unknown44 / 0x1C;
            k = k * 0x1C;
            Feed__Q23Snd12CEAXABLKDecfPvii(node->Unknown1C, node->Unknown34, k * 4, k);
            node->Unknown40 = 1;
        }
        while (n != 0) {
            got = Decode__Q23Snd12CEAXABLKDecfPPfi(node->Unknown1C, &dst, n);
            dst += got;
            used += got;
            node->Unknown20 += got;
            if (got < n) {
                int rem;
                int cnt;
                n -= got;
                rem = node->Unknown44 % 0x1C;
                node->Unknown20 = node->Unknown44 - rem;
                cnt = node->Unknown48 - node->Unknown20 + 1;
                Feed__Q23Snd12CEAXABLKDecfPvii(node->Unknown1C, node->Unknown34 + (node->Unknown20 / 0x1C) * 15, cnt * 4, cnt);
                if (node->Unknown3C == 0) {
                    history = GetState__Q23Snd12CEAXABLKDecf(node->Unknown1C);
                    node->Unknown4C = history.Unknown0;
                    node->Unknown50 = history.Unknown4;
                    got = Decode__Q23Snd12CEAXABLKDecfPPfi(node->Unknown1C, &dst, n);
                    dst += got;
                    node->Unknown20 += got;
                    node->Unknown3C = 1;
                    used += got;
                    n -= got;
                } else {
                    history.Unknown0 = node->Unknown4C;
                    history.Unknown4 = node->Unknown50;
                    SetState__Q23Snd12CEAXABLKDecfPQ23Snd8XAFSTATE(node->Unknown1C, &history);
                    scratchCursor = scratch.Unknown8;
                    got = Decode__Q23Snd12CEAXABLKDecfPPfi(node->Unknown1C, &scratchCursor, rem);
                    node->Unknown20 += got;
                }
            } else {
                n -= got;
            }
        }
        return used;
    }
    while (n > 0) {
        got = Decode__Q23Snd12CEAXABLKDecfPPfi(node->Unknown1C, &dst, n);
        dst += got;
        n -= got;
        node->Unknown20 += got;
        used += got;
        if (got < n) {
            int cnt = node->Unknown28 - node->Unknown24 + 1;
            node->Unknown20 = node->Unknown24;
            Feed__Q23Snd12CEAXABLKDecfPvii(node->Unknown1C, node->Unknown2C, cnt * 4, cnt);
        }
    }
    return used;
}
#endif
