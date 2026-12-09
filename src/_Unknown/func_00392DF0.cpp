#include "common.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00392DF0", func_00392DF0);
#ifdef SKIP_ASM
// Fills a table of 640 sine values, 512 steps to a turn (unnamed); returns the table.
extern "C" float* func_00392DF0(float* table)
{
    for (int i = 0; i < 640; i++) {
        table[i] = EA::Math::fSin(i * 0.012271846f);
    }
    return table;
}
#endif
