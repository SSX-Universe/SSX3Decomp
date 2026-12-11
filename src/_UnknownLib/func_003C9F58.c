#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9F58", SFILTER_unpackxaf);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x1C];
    int Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
} tUnknown003C9F58;

int Decode__Q23Snd12CEAXABLKDecfPPfi(int source, int** output, int count);
void* memset(void* dest, int value, unsigned int size);

int SFILTER_unpackxaf(tUnknown003C9F58* stream, int count, int unused, int* output)
{
    int read;
    if (stream->Unknown28 >= stream->Unknown24) {
        return -1;
    }
    read = Decode__Q23Snd12CEAXABLKDecfPPfi(stream->Unknown1C, &output, count);
    stream->Unknown28 += read;
    output += read;
    if (read < count) {
        count -= read;
        memset(output, 0, count * 4);
        read += count;
    }
    return read;
}
#endif
