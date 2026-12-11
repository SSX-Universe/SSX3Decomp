#include "common.h"

INCLUDE_ASM("_Unknown/func_00316A00", initBlockManRecord__FPi);
#ifdef SKIP_ASM
// Clears four words and sets the fifth to 0x10; returns the record.
int* initBlockManRecord(int* record)
{
    record[0] = 0;
    record[4] = 0x10;
    record[1] = 0;
    record[2] = 0;
    record[3] = 0;
    return record;
}
#endif
