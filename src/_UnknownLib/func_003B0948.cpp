#include "common.h"
#include "movie/ps2sonycodec.h"

INCLUDE_ASM("_UnknownLib/func_003B0948", __23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// 56.50%: same behaviour, see docs/problematic_functions.md. Retail keeps every store of the inlined list
// constructors, including the poison values and the second self-link; ours drops the dead ones.
// Starts with both frame lists empty and neither buffer allocated.
PS2_SONY_CODEC_INTERNAL::PS2_SONY_CODEC_INTERNAL()
{
    mMpegBuffer = 0;
    mChunkBuffer = 0;
}
#endif
