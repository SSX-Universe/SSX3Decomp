#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00290C10", TABLE_Scale__Fif);
#ifdef SKIP_ASM
extern AudioTable D_00445898[]; // the numbered audio curves (see docs/unnamed_symbols.md)

float TABLE_Scale(int table, float value)
{
    return TABLE_Scale(&D_00445898[table], value);
}
#endif
