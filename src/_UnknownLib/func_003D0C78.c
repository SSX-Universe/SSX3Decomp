#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D0C78", PATHI_skipnextaction);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    int Unknown4;
    unsigned int Unknown8;
} tUnknown003D0C78;

// Sets a flag on the record 0x10 bytes past base, unless that is past end.
void PATHI_skipnextaction(char* base, char* end)
{
    tUnknown003D0C78* record = (tUnknown003D0C78*)(base + 0x10);
    if (end >= (char*)record) {
        record->Unknown8 |= 0x4000000;
    }
}
#endif
