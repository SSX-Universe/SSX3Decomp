#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9B10", SFILTER_unpacklf);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x1C];
    short* Unknown1C;
    unsigned int Unknown20;
    unsigned int Unknown24;
    unsigned int Unknown28;
    int Unknown2C;
} tUnknown003C9B10;

void MIXI_convert16tofloat(int count, short* source, int* output);

int SFILTER_unpacklf(tUnknown003C9B10* stream, int count, int unused, int* output)
{
    while (count > 0) {
        int block = stream->Unknown28 - stream->Unknown20 + 1;
        if (count < block) {
            block = count;
        }
        if (stream->Unknown2C) {
            MIXI_convert16tofloat(block, stream->Unknown1C + stream->Unknown20, output);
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
