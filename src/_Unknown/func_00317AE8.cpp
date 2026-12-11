#include "common.h"

INCLUDE_ASM("_Unknown/func_00317AE8", UpdateFloatRange);
#ifdef SKIP_ASM
// Running statistics of the samples added (unnamed): their sum and sum of squares, the smallest and largest, and
// how many there are.
struct tUnknownSampleStats {
    /* 0x00 */ float Sum;
    /* 0x04 */ float SumOfSquares;
    /* 0x08 */ float Min;
    /* 0x0C */ float Max;
    /* 0x10 */ int Count;
};

extern "C" void UpdateFloatRange(tUnknownSampleStats* stats, float sample)
{
    if (stats->Count == 0) {
        stats->Max = sample;
        stats->Min = sample;
    } else {
        if (sample < stats->Min) {
            stats->Min = sample;
        }
        if (stats->Max < sample) {
            stats->Max = sample;
        }
    }
    stats->Sum += sample;
    stats->SumOfSquares += sample * sample;
    stats->Count++;
}
#endif
