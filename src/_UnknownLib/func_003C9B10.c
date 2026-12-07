#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9B10", func_003C9B10);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x1C];
    short* Unknown1C;
    unsigned int Unknown20;
    unsigned int Unknown24;
    unsigned int Unknown28;
    int Unknown2C;
} tUnknown003C9B10;

void func_003C9E50(int count, short* source, int* output);

int func_003C9B10(tUnknown003C9B10* stream, int count, int unused, int* output)
{
    while (count > 0) {
        int block = stream->Unknown28 - stream->Unknown20 + 1;
        if (count < block) {
            block = count;
        }
        if (stream->Unknown2C) {
            func_003C9E50(block, stream->Unknown1C + stream->Unknown20, output);
        }
        stream->Unknown20 += block;
        output += block;
        count -= block;
        if (stream->Unknown28 < stream->Unknown20) {
            stream->Unknown20 = stream->Unknown24;
        }
    }
    return 1;
}
#endif
