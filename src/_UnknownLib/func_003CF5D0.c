#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF5D0", SFILTER_splitter);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names).
typedef struct tUnknownNode tUnknownNode;
struct tUnknownNode {
    int (*Unknown00)(tUnknownNode* node, int frames, char* output, char* work, int unknown);
};

typedef struct {
    char Unknown00[0x8];
    tUnknownNode* Unknown08;    // the node it pulls its input from
    char Unknown0C[0x10];
    void* Unknown1C;            // the copy buffer
    int Unknown20;              // its capacity in floats
    short Unknown24;            // set when the next call must pull fresh input
    short Unknown26;            // set while the copy buffer is empty
} tUnknownSplitter;

void SNDMEMI_free__FPv(void* memory);
void* SNDMEMI_allocz__Fi(int size);
void func_003C51E8(void* dest, void* source, int size);

// Filter callback of the splitter node: feeds one input to two consumers, pulling it once and replaying a copy.
// Returns the number of frames, or the input's result when that is 0 or less.
int SFILTER_splitter(tUnknownSplitter* self, int frames, char* work, char* output)
{
    int bytes;
    int result;
    if (self->Unknown24 != 0) {
        self->Unknown24 = 0;
        self->Unknown26 = 1;
    }
    bytes = frames * 4;
    if (self->Unknown20 < frames) {
        if (self->Unknown1C != 0) {
            SNDMEMI_free__FPv(self->Unknown1C);
        }
        self->Unknown1C = SNDMEMI_allocz__Fi(bytes);
        self->Unknown20 = frames;
    }
    if (self->Unknown26 != 0) {
        result = self->Unknown08->Unknown00(self->Unknown08, frames, output, work, 1);
        if (result <= 0) {
            return result;
        }
        func_003C51E8(output, work, bytes);
        func_003C51E8(self->Unknown1C, work, bytes);
        self->Unknown26 = 0;
    } else {
        func_003C51E8(output, self->Unknown1C, bytes);
        self->Unknown24 = 1;
    }
    return frames;
}
#endif
