#include "common.h"
#include "movie/ps2sonycodec.h"

INCLUDE_ASM("_UnknownLib/func_003B0FA0", GetCurrentFrameNumber__23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
unsigned int PS2_SONY_CODEC_INTERNAL::GetCurrentFrameNumber() {
    return mCurrentFrameNumber;
}
#endif
