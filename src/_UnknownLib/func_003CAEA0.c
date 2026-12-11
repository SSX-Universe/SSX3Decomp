#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CAEA0", stretchframesneeded);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct {
    char Unknown00[0x1C];
    unsigned char* Unknown1C; // the byte stream determineaction reads
    float Unknown20;
    float Unknown24;          // the ratio
    float Unknown28;          // the running error
    int Unknown2C;            // the block size
    int Unknown30;            // the input available
    int Unknown34;
    int Unknown38;
} tUnknown003CAEA0;

typedef struct {
    unsigned char* Data;
    float Error;
} tUnknownCursor;

int determineaction(int n, unsigned char** data, float* err, float ratio);

// Works out, without producing anything, how many samples the next `wanted` output samples would take
// (stretchframesneeded in DevvyDont's decomp; name kept func_). 86.3%: see docs/problematic_functions.md.
int stretchframesneeded(tUnknown003CAEA0* self, int wanted)
{
    tUnknownCursor cursor;
    int total;
    int step;
    int available;
    int used;
    int block;
    int limit;
    if (self->Unknown38 < wanted) {
        wanted -= self->Unknown38;
        cursor.Data = self->Unknown1C;
        cursor.Error = self->Unknown28;
        total = 0;
        step = 0;
        available = self->Unknown30;
        if (wanted > 0 && available >= self->Unknown2C) {
            do {
                step = 0;
                if (available >= self->Unknown2C * 2) {
                    step = determineaction(self->Unknown2C, &cursor.Data, &cursor.Error, self->Unknown24);
                }
                if (step >= 0) {
                    block = self->Unknown2C;
                    used = block + step;
                    limit = block;
                } else {
                    limit = self->Unknown2C;
                    block = limit * 2;
                    used = block + step;
                }
                total += block;
                available -= block;
                if (used >= wanted) {
                    wanted = 0;
                } else {
                    wanted -= used;
                }
            } while (wanted > 0 && available >= limit);
        }
        if (step > 0) {
            total += self->Unknown2C;
        }
        if (wanted > 0) {
            if (available < wanted) {
                total += available;
            } else {
                total += wanted;
            }
        }
        if (self->Unknown34 < total) {
            return total - self->Unknown34;
        }
    }
    return 0;
}
#endif
