#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sover", SNDover);
#ifdef SKIP_ASM
// Whether a sound has finished playing.
int SNDover(int handle)
{
    return func_003BA6E8(handle) < 0;
}
#endif
