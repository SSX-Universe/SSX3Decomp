#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CADF0", transferframes);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x38];
    int Unknown38;
    int Unknown3C;
    char Unknown40[0x7F8];
    int Unknown838[1];
} tUnknown003CADF0;

void func_003C51E8(int* dest, int* source, int size);

int transferframes(tUnknown003CADF0* stream, int* remaining, int** output)
{
    int count = stream->Unknown38;
    if (count >= *remaining) {
        count = *remaining;
    }
    func_003C51E8(*output, &stream->Unknown838[stream->Unknown3C], count * 4);
    stream->Unknown3C += count;
    stream->Unknown38 -= count;
    *remaining -= count;
    *output += count;
    return count;
}
#endif
