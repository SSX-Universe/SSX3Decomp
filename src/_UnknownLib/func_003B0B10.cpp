#include "common.h"

// The MPEG bitstream callback pair: this one forwards to func_003B0B40 (feeds the decoder's next chunk to the
// MPEG library) with the arguments rotated, and reports success.
void func_003B0B40(void* player, void* mpeg, void* unused);

INCLUDE_ASM("_UnknownLib/func_003B0B10", func_003B0B10__FPvN20);
#ifdef SKIP_ASM
int func_003B0B10(void* mpeg, void* unused, void* player)
{
    func_003B0B40(player, mpeg, unused);
    return 1;
}
#endif
