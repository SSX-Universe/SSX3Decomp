#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4B70", SNDPLATFORM_memalloc);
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
extern unsigned short D_0050A910; // the most segments allowed
void SNDDRV_clipsegment(int* start, int* length); // clips a free gap to what the SPU can use
int sceSifAllocIopHeap(int size);

// Allocates sound memory (SNDPLATFORM_memalloc in DevvyDont's decomp; name kept func_): play location 0x100 takes
// size + 0x40 bytes of IOP heap; otherwise it finds the first gap of the sorted segment table, clipped by
// SNDDRV_clipsegment, that holds the size in 64-byte units, inserts the segment there and returns its byte address,
// or 0 when nothing fits.
int SNDPLATFORM_memalloc(int type, int size)
{
    int start;
    int length;
    int i;
    int j;
    int gapStart;
    tUnknownSegment* segment;
    tUnknownSegment* prev;

    i = 0;
    if (type == 0x100) {
        return sceSifAllocIopHeap(size + 0x40);
    }
    if (SndDrvPs2.Count >= D_0050A910) {
        return 0;
    }
    size += 0x3F;
    size >>= 6;
    if (SndDrvPs2.Count == 0) {
        start = SndDrvPs2.Low;
        length = SndDrvPs2.High - SndDrvPs2.Low;
        SNDDRV_clipsegment(&start, &length);
        if (length < size) {
            return 0;
        }
    } else {
        for (i = 0; i < SndDrvPs2.Count; i++) {
            segment = &SndDrvPs2.Segments[i];
            if (i == 0) {
                gapStart = SndDrvPs2.Low;
            } else {
                prev = &SndDrvPs2.Segments[i - 1];
                gapStart = prev->Start;
                gapStart += prev->Size;
            }
            start = gapStart;
            length = segment->Start - gapStart;
            SNDDRV_clipsegment(&start, &length);
            if (length >= size) {
                for (j = SndDrvPs2.Count; i < j; j--) {
                    SndDrvPs2.Segments[j] = SndDrvPs2.Segments[j - 1];
                }
                goto insert;
            }
        }
        prev = &SndDrvPs2.Segments[i - 1];
        start = prev->Start + prev->Size;
        length = SndDrvPs2.High - start;
        SNDDRV_clipsegment(&start, &length);
        if (length >= size) {
            goto insert;
        }
        return 0;
    }
insert:
    segment = &SndDrvPs2.Segments[i];
    segment->Start = start;
    segment->Size = size;
    SndDrvPs2.Count++;
    return start << 6;
}
#endif
