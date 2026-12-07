#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9A00", func_003C9A00);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x1C];
    short* Unknown1C;
    unsigned int Unknown20;
    unsigned int Unknown24;
    int Unknown28;
} tUnknown003C9A00;

void func_003C9E50(int count, short* source, int* output);
void* memset(void* dest, int value, unsigned int size);

int func_003C9A00(tUnknown003C9A00* stream, int count, int unused, int* output)
{
    unsigned int position = stream->Unknown20;
    unsigned int end = stream->Unknown24;
    if (position >= end) {
        return -1;
    }
    stream->Unknown20 = position + count;
    if (position + count < end) {
        if (stream->Unknown28) {
            func_003C9E50(count, stream->Unknown1C + position, output);
        }
    } else {
        int left = end - position;
        if (stream->Unknown28) {
            func_003C9E50(left, stream->Unknown1C + position, output);
        }
        memset(output + left, 0, (count - left) * 4);
    }
    return 1;
}
#endif
