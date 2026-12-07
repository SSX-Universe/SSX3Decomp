#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9360", func_003C9360);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x1C];
    unsigned int Unknown1C; // the length
    unsigned int Unknown20; // the position
    char Unknown24[4];
    void* Unknown28;
} tUnknown003C9360;

int func_003CDE68(void* source, int** output, int count);
void* memset(void* dest, int value, unsigned int size);

// Reads count words, zeroing any the source can't supply.
int func_003C9360(tUnknown003C9360* object, int count, int unknown, int* output)
{
    int read;
    if (object->Unknown20 >= object->Unknown1C) {
        return -1;
    }
    read = func_003CDE68(object->Unknown28, &output, count);
    object->Unknown20 += read;
    output += read;
    if (read < count) {
        count -= read;
        memset(output, 0, count * 4);
    }
    return 1;
}
#endif
