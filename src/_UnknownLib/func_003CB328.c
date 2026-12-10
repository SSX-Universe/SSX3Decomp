#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CB328", func_003CB328);
#ifdef SKIP_ASM
// A filter node: its process function is at +0x0 (no source names; only what this function uses is declared).
struct tUnknownClipNode;
typedef int (*tUnknownClipFn)(struct tUnknownClipNode* node, int frames, short* dst, short* src, int requester);
typedef struct tUnknownClipNode {
    tUnknownClipFn Process;             // 0x00
    char Unknown04[4];
    struct tUnknownClipNode* Input;     // 0x08: the node feeding it
    char Unknown0C[0xE];
    unsigned char Requester;            // 0x1A
    char Unknown1B[5];
    short Min;                          // 0x20
    char Unknown22[0xE];
    short Max;                          // 0x30
    char Unknown32[0xE];
    short Gain;                         // 0x40: the scale, in 1/128ths
} tUnknownClipNode;

// Clips samples and scales them (a filter node's process function; SFILTER_clip in DevvyDont's decomp, name kept
// func_): pulls the input from the node feeding it, if any, passing on a result of 0 or less; each 16-bit sample is
// clamped to the node's range and multiplied by the gain >> 7, four at a time.
int func_003CB328(tUnknownClipNode* clipper, int n, short* src, short* dst)
{
    int i;
    short* sp;
    short* dp;
    int framesIn;
    if (clipper->Input) {
        framesIn = clipper->Input->Process(clipper->Input, n, dst, src, clipper->Requester);
        if (framesIn <= 0) {
            return framesIn;
        }
    }
    sp = src;
    dp = dst;
    for (i = 0; i < n; i += 4) {
        int sample0, sample1, sample2, sample3;
        short clipped0, clipped1, clipped2, clipped3;
        sample0 = sp[0];
        if (sample0 > clipper->Max)
            clipped0 = clipper->Max;
        else if (sample0 < clipper->Min)
            clipped0 = clipper->Min;
        else
            clipped0 = sample0;
        sample1 = sp[1];
        if (sample1 > clipper->Max)
            clipped1 = clipper->Max;
        else if (sample1 < clipper->Min)
            clipped1 = clipper->Min;
        else
            clipped1 = sample1;
        sample2 = sp[2];
        if (sample2 > clipper->Max)
            clipped2 = clipper->Max;
        else if (sample2 < clipper->Min)
            clipped2 = clipper->Min;
        else
            clipped2 = sample2;
        sample3 = sp[3];
        if (sample3 > clipper->Max)
            clipped3 = clipper->Max;
        else if (sample3 < clipper->Min)
            clipped3 = clipper->Min;
        else
            clipped3 = sample3;
        dp[0] = (clipped0 * clipper->Gain) >> 7;
        dp[1] = (clipped1 * clipper->Gain) >> 7;
        dp[2] = (clipped2 * clipper->Gain) >> 7;
        dp[3] = (clipped3 * clipper->Gain) >> 7;
        sp += 4;
        dp += 4;
    }
    return n;
}
#endif
