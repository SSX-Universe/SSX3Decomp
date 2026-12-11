#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF740", SFILTER_source);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x1C];
    char* Unknown1C;
} tUnknown003CF740;

void func_003C51E8(void* dest, const void* src, int size);

// Copies the next count words of the object's data to dest.
int SFILTER_source(tUnknown003CF740* object, int count, int unused, void* dest)
{
    func_003C51E8(dest, object->Unknown1C, count * 4);
    object->Unknown1C += count * 4;
    return count;
}
#endif
