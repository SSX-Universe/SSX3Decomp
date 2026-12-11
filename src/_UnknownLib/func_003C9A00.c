#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9A00", SFILTER_unpackf);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x1C];
    short* Unknown1C;
    unsigned int Unknown20;
    unsigned int Unknown24;
    int Unknown28;
} tUnknown003C9A00;

void MIXI_convert16tofloat(int count, short* source, int* output);
void* memset(void* dest, int value, unsigned int size);

int SFILTER_unpackf(tUnknown003C9A00* stream, int count, int unused, int* output)
{
    unsigned int position = stream->Unknown20;
    unsigned int end = stream->Unknown24;
    if (position >= end) {
        return -1;
    }
    stream->Unknown20 = position + count;
    if (position + count < end) {
        if (stream->Unknown28) {
            MIXI_convert16tofloat(count, stream->Unknown1C + position, output);
        }
    } else {
        int left = end - position;
        if (stream->Unknown28) {
            MIXI_convert16tofloat(left, stream->Unknown1C + position, output);
        }
        memset(output + left, 0, (count - left) * 4);
    }
    return 1;
}
#endif
