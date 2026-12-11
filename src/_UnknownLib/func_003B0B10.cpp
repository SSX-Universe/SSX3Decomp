#include "common.h"

// The MPEG bitstream callback pair: this one forwards to FeedMpegData (feeds the decoder's next chunk to the
// MPEG library) with the arguments rotated, and reports success.
void FeedMpegData(void* player, void* mpeg, void* unused);

INCLUDE_ASM("_UnknownLib/func_003B0B10", MpegCallback__FPvN20);
#ifdef SKIP_ASM
int MpegCallback(void* mpeg, void* unused, void* player)
{
    FeedMpegData(player, mpeg, unused);
    return 1;
}
#endif
