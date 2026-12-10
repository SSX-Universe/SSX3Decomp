#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4EC8", func_003C4EC8);
#ifdef SKIP_ASM
typedef struct {
    unsigned short Start;
    unsigned short Size;
} tUnknownSegment;

// The sound driver's state (only the SPU RAM segment table is named).
typedef struct {
    char Unknown000[0x1A98];
    unsigned short Count; // allocated segments
    unsigned short Low;
    unsigned short High;
    unsigned short Max;
    tUnknownSegment* Segments;
} tUnknownDriver;

extern tUnknownDriver D_0050AD00;
void func_003C4AF8(int* start, int* length); // clips a free gap to what the SPU can use

// Finds the largest free block of SPU RAM (SNDPLATFORM_memlargestunused in DevvyDont's decomp; name kept func_):
// checks the gaps before, between and after the allocated segments, stores the block's byte address in *out and
// returns its size in bytes.
int func_003C4EC8(int* out)
{
    int start;
    int length;
    int best = 0;
    int i;
    tUnknownSegment* seg;
    tUnknownSegment* prev;

    if (D_0050AD00.Count == 0) {
        start = D_0050AD00.Low;
        length = D_0050AD00.High - D_0050AD00.Low;
        func_003C4AF8(&start, &length);
        best = length;
        *out = start;
    } else {
        for (i = 0; i < D_0050AD00.Count; i++) {
            seg = &D_0050AD00.Segments[i];
            if (i == 0) {
                start = seg->Start;
                length = seg->Start - 321;
                func_003C4AF8(&start, &length);
                if (best < length) {
                    best = length;
                    *out = start;
                }
            } else {
                prev = &D_0050AD00.Segments[i - 1];
                start = prev->Start + prev->Size;
                length = seg->Start - start;
                func_003C4AF8(&start, &length);
                if (best < length) {
                    best = length;
                    *out = start;
                }
            }
        }
        prev = &D_0050AD00.Segments[i - 1];
        start = prev->Start + prev->Size;
        length = D_0050AD00.Max - start;
        func_003C4AF8(&start, &length);
        if (best < length) {
            best = length;
            *out = start;
        }
    }
    *out <<= 6;
    return best << 6;
}
#endif
