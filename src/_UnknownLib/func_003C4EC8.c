#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4EC8", SNDDRV_memlargest);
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

extern tUnknownDriver SndDrvPs2;
void SNDDRV_clipsegment(int* start, int* length); // clips a free gap to what the SPU can use

// Finds the largest free block of SPU RAM (SNDPLATFORM_memlargestunused in DevvyDont's decomp; name kept func_):
// checks the gaps before, between and after the allocated segments, stores the block's byte address in *out and
// returns its size in bytes.
int SNDDRV_memlargest(int* out)
{
    int start;
    int length;
    int best = 0;
    int i;
    tUnknownSegment* seg;
    tUnknownSegment* prev;

    if (SndDrvPs2.Count == 0) {
        start = SndDrvPs2.Low;
        length = SndDrvPs2.High - SndDrvPs2.Low;
        SNDDRV_clipsegment(&start, &length);
        best = length;
        *out = start;
    } else {
        for (i = 0; i < SndDrvPs2.Count; i++) {
            seg = &SndDrvPs2.Segments[i];
            if (i == 0) {
                start = seg->Start;
                length = seg->Start - 321;
                SNDDRV_clipsegment(&start, &length);
                if (best < length) {
                    best = length;
                    *out = start;
                }
            } else {
                prev = &SndDrvPs2.Segments[i - 1];
                start = prev->Start + prev->Size;
                length = seg->Start - start;
                SNDDRV_clipsegment(&start, &length);
                if (best < length) {
                    best = length;
                    *out = start;
                }
            }
        }
        prev = &SndDrvPs2.Segments[i - 1];
        start = prev->Start + prev->Size;
        length = SndDrvPs2.Max - start;
        SNDDRV_clipsegment(&start, &length);
        if (best < length) {
            best = length;
            *out = start;
        }
    }
    *out <<= 6;
    return best << 6;
}
#endif
