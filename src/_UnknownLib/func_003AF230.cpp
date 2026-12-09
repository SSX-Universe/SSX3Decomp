#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003AF230", func_003AF230__FP13tUnknownArrayUi);
#ifdef SKIP_ASM
struct tUnknownArray {
    char* Data;
    unsigned int Count;
};

// Element index of an array of 0x34-byte records; a null pointer when the index is past the count.
void* func_003AF230(tUnknownArray* array, unsigned int index)
{
    if (array->Count < index) {
        return 0;
    }
    return array->Data + index * 0x34;
}
#endif
