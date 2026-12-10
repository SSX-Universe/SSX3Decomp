#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CAFD0", func_003CAFD0);
#ifdef SKIP_ASM
// The time-stretch filter's state; only what this function uses is declared.
typedef struct {
    char Unknown00[0x1C];
    unsigned char* Unknown1C; // the side-band stream func_003CAB28 reads
    char Unknown20[4];
    float Unknown24;          // the stretch ratio
    float Unknown28;          // the running sample error
    int Unknown2C;            // the window size, in frames
    int Unknown30;            // the frames of input left
    int Unknown34;            // the frames held in Unknown40
    char Unknown38[8];
    int Unknown40[1];         // the window kept for the next call
} tUnknownStretchState;

int func_003CADF0(tUnknownStretchState* self, int* wanted, int** output);
int func_003CAB28(int n, unsigned char** data, float* err, float t);
int func_003CAC88(tUnknownStretchState* self, char** input, int shift);
void func_003C51E8(void* dest, void* source, int size);

// Produces time-scaled output frames from input frames at the ratio in the state (stretch in DevvyDont's decomp; name
// kept func_): hands out the frames that are ready, then while a window of input remains decides an action (when two
// windows are there), applies it and hands out again. A positive last shift keeps one window back; whatever is still
// wanted is copied straight from the input.
int func_003CAFD0(tUnknownStretchState* self, int cnt, char* buf, char* dst)
{
    int total = func_003CADF0(self, &cnt, (int**)&dst);
    int shift;
    if (cnt == 0)
        return total;
    shift = 0;
    while (cnt > 0) {
        int hi = self->Unknown30;
        int lo = self->Unknown2C;
        if (hi < lo)
            break;
        shift = 0;
        if (self->Unknown30 >= self->Unknown2C * 2)
            shift = func_003CAB28(self->Unknown2C, &self->Unknown1C, &self->Unknown28, self->Unknown24);
        func_003CAC88(self, &buf, shift);
        total += func_003CADF0(self, &cnt, (int**)&dst);
    }
    if (shift > 0) {
        func_003C51E8(&self->Unknown40[0], buf, self->Unknown2C * 4);
        self->Unknown34 = self->Unknown2C;
        buf += self->Unknown2C * 4;
    }
    if (cnt > 0) {
        int n = self->Unknown30;
        if (n >= cnt)
            n = cnt;
        total += n;
        func_003C51E8(dst, buf, n * 4);
        self->Unknown30 -= n;
    }
    return total;
}
#endif
